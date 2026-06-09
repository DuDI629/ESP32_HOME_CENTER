// ============================================================
// ESP32 HomeCenter - 控制面板前端
// ============================================================

const STATUS_URL = '/api/status';
const IR_CMDS_URL = '/api/ir/commands';
const IR_LEARN_URL = '/api/ir/learn';
const IR_DELETE_URL = '/api/ir/delete';
const INTERVAL_MS = 5000;
const LEARN_TIMEOUT_MS = 30000;
const LEARN_POLL_MS = 500;

// —— WiFi DOM ——
const elDeviceName = document.getElementById('device-name');
const elWifiDot    = document.getElementById('wifi-dot');
const elWifiSsid   = document.getElementById('wifi-ssid');
const elWifiIp     = document.getElementById('wifi-ip');
const elWifiRssi   = document.getElementById('wifi-rssi');
const elUpdateTime = document.getElementById('update-time');

// —— IR DOM ——
const elIrNameInput  = document.getElementById('ir-name-input');
const elIrLearnBtn   = document.getElementById('ir-learn-btn');
const elIrLearnStatus = document.getElementById('ir-learn-status');
const elIrCmdList    = document.getElementById('ir-command-list');
const elIrBusyDot    = document.getElementById('ir-busy-dot');

// —— 学习状态 ——
let _learnPollTimer = null;

// ============================================================
// WiFi 状态
// ============================================================
function fetchStatus() {
    fetch(STATUS_URL)
        .then(res => res.json())
        .then(updateUI)
        .catch(err => {
            console.error('状态请求失败:', err);
            setOffline();
        });
}

function updateUI(data) {
    elDeviceName.textContent = data.device || '--';

    const wifi = data.wifi || {};
    const connected = wifi.connected === true;

    if (connected) {
        elWifiDot.className = 'status-dot online';
        elWifiSsid.textContent = wifi.ssid || '--';
        elWifiIp.textContent = wifi.ip || '--';
        elWifiRssi.textContent = (wifi.rssi != null) ? wifi.rssi + ' dBm' : '--';
    } else {
        setOffline();
    }

    const now = new Date();
    elUpdateTime.textContent = '更新于 ' + now.toLocaleTimeString('zh-CN');
}

function setOffline() {
    elWifiDot.className = 'status-dot offline';
    elWifiSsid.textContent = '未连接';
    elWifiIp.textContent = '--';
    elWifiRssi.textContent = '--';
}

// ============================================================
// 红外命令列表
// ============================================================
function loadIrCommands() {
    fetch(IR_CMDS_URL)
        .then(res => res.json())
        .then(renderIrList)
        .catch(err => console.error('红外命令加载失败:', err));
}

function renderIrList(commands) {
    elIrCmdList.innerHTML = '';

    if (!commands || commands.length === 0) {
        elIrCmdList.innerHTML = '<p class="placeholder">暂无红外命令，输入名称后按遥控器按键点学习</p>';
        return;
    }

    commands.forEach(cmd => {
        const div = document.createElement('div');
        div.className = 'ir-item';

        const name = document.createElement('span');
        name.className = 'ir-name';
        name.textContent = cmd.name;

        const info = document.createElement('span');
        info.className = 'ir-info';
        info.textContent = '协议' + cmd.protocol + ' · ' + cmd.bits + 'bit';

        const delBtn = document.createElement('button');
        delBtn.className = 'btn btn-delete';
        delBtn.textContent = '🗑';
        delBtn.title = '删除';
        delBtn.addEventListener('click', () => deleteIr(cmd.name));

        div.appendChild(name);
        div.appendChild(info);
        div.appendChild(delBtn);
        elIrCmdList.appendChild(div);
    });
}

// ============================================================
// 学习
// ============================================================
elIrLearnBtn.addEventListener('click', () => {
    const name = elIrNameInput.value.trim();
    if (!name) {
        elIrLearnStatus.style.display = 'block';
        elIrLearnStatus.textContent = '⚠️ 请先输入命令名称';
        elIrLearnStatus.style.color = '#f87171';
        return;
    }

    startLearn(name);
});

function startLearn(name) {
    const url = IR_LEARN_URL + '?name=' + encodeURIComponent(name);

    fetch(url, { method: 'POST' })
        .then(res => res.json())
        .then(data => {
            if (!data.ok) {
                showLearnError(data.error || '启动失败');
                return;
            }

            // 进入学习模式
            setLearnUI(true);
            elIrLearnStatus.style.color = '#fbbf24';
            elIrLearnStatus.textContent = '📡 等待红外信号... （' + (LEARN_TIMEOUT_MS / 1000) + '秒超时）';

            const startTime = Date.now();

            // 轮询等待命令出现
            if (_learnPollTimer) clearInterval(_learnPollTimer);
            _learnPollTimer = setInterval(() => {
                // 超时？
                if (Date.now() - startTime >= LEARN_TIMEOUT_MS) {
                    clearInterval(_learnPollTimer);
                    _learnPollTimer = null;
                    setLearnUI(false);
                    elIrLearnStatus.style.color = '#f87171';
                    elIrLearnStatus.textContent = '⏰ 学习超时，未收到红外信号';
                    return;
                }

                // 检查是否有新命令
                fetch(IR_CMDS_URL)
                    .then(res => res.json())
                    .then(cmds => {
                        const found = cmds.some(c => c.name === name);
                        if (found) {
                            clearInterval(_learnPollTimer);
                            _learnPollTimer = null;
                            setLearnUI(false);
                            elIrLearnStatus.style.color = '#22c55e';
                            elIrLearnStatus.textContent = '✅ 学习成功！';
                            elIrNameInput.value = '';
                            loadIrCommands();
                        }
                    })
                    .catch(() => {}); // 轮询中忽略网络错误
            }, LEARN_POLL_MS);
        })
        .catch(err => {
            console.error('学习请求失败:', err);
            showLearnError('网络请求失败');
        });
}

function showLearnError(msg) {
    elIrLearnStatus.style.display = 'block';
    elIrLearnStatus.style.color = '#f87171';
    elIrLearnStatus.textContent = '❌ ' + msg;
}

function setLearnUI(active) {
    elIrLearnBtn.disabled = active;
    elIrNameInput.disabled = active;
    elIrBusyDot.style.display = active ? 'inline' : 'none';
    elIrLearnStatus.style.display = active ? 'block' : 'block';

    if (!active) {
        setTimeout(() => {
            if (elIrLearnStatus.style.color === 'rgb(34, 197, 94)' ||
                elIrLearnStatus.style.color === '#22c55e') {
                // 成功提示保留，不隐藏
            } else {
                elIrLearnStatus.style.display = 'none';
            }
        }, 3000);
    }
}

// ============================================================
// 删除
// ============================================================
function deleteIr(name) {
    if (!confirm('确定删除 "' + name + '" 吗？')) return;

    const url = IR_DELETE_URL + '?name=' + encodeURIComponent(name);

    fetch(url, { method: 'POST' })
        .then(res => res.json())
        .then(data => {
            if (data.ok) {
                loadIrCommands();
            } else {
                alert('删除失败: ' + (data.error || '未知错误'));
            }
        })
        .catch(err => {
            console.error('删除请求失败:', err);
            alert('删除请求失败');
        });
}

// ============================================================
// 启动
// ============================================================
fetchStatus();
loadIrCommands();
setInterval(fetchStatus, INTERVAL_MS);
setInterval(loadIrCommands, INTERVAL_MS);
