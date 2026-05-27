// Keyboard Layout Specifications (4 rows x 12 cols per half)
const COLS_PER_HALF = 12;
const ROWS = 4;

// Keymap layout definitions (labels shown on keycaps)
const KEYMAP_LABELS = {
    base: {
        left: [
            ['ESC', 'Q', 'W', 'E', 'R', 'T', 'TAB', '[', ']', '{', '}', '\\'],
            ['CTRL', 'A', 'S', 'D', 'F', 'G', 'CAPS', ';', '\'', ':', '"', '|'],
            ['SHIFT', 'Z', 'X', 'C', 'V', 'B', ',', '.', '/', '<', '>', '?'],
            ['ALT', 'GUI', 'DEL', 'LWR', 'SPC', 'ENT', 'BKSP', '-', '=', '+', '_', '`']
        ],
        right: [
            ['`', '1', '2', '3', '4', '5', 'Y', 'U', 'I', 'O', 'P', 'BKSP'],
            ['TAB', '(', ')', '{', '}', '\\', 'H', 'J', 'K', 'L', 'ENT', 'CTRL'],
            ['CAPS', '[', ']', '<', '>', '|', 'N', 'M', ',', '.', 'SHIFT', 'UP'],
            ['ALT', 'GUI', 'DEL', 'SPC', 'SPC', 'SPC', 'RSE', 'LEFT', 'DOWN', 'RIGHT', 'HOME', 'END']
        ]
    },
    lower: {
        left: [
            ['~', '1', '2', '3', '4', '5', 'TAB', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS'],
            ['TRNS', '!', '@', '#', '$', '%', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS'],
            ['TRNS', '^', '&', '*', '(', ')', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS'],
            ['TRNS', 'TRNS', 'TRNS', 'LWR', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS']
        ],
        right: [
            ['TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', '6', '7', '8', '9', '0', 'TRNS'],
            ['TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', '-', '=', '[', ']', 'TRNS'],
            ['TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS'],
            ['TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS']
        ]
    },
    raise: {
        left: [
            ['TRNS', 'F1', 'F2', 'F3', 'F4', 'F5', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS'],
            ['TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS'],
            ['TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS'],
            ['TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS']
        ],
        right: [
            ['TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'F6', 'F7', 'F8', 'F9', 'F10', 'TRNS'],
            ['TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'LEFT', 'DOWN', 'UP', 'RIGHT', 'F11', 'TRNS'],
            ['TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'F12', 'TRNS'],
            ['TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'RSE', 'TRNS', 'TRNS', 'TRNS', 'TRNS', 'TRNS']
        ]
    }
};

// UI Elements
const leftGrid = document.getElementById('left-grid');
const rightGrid = document.getElementById('right-grid');
const pollSlider = document.getElementById('poll-rate');
const pollVal = document.getElementById('poll-rate-val');
const bounceSlider = document.getElementById('bounce-noise');
const bounceVal = document.getElementById('bounce-noise-val');
const targetKeyDisplay = document.getElementById('target-key-display');
const integratorFill = document.getElementById('integrator-fill');
const integratorVal = document.getElementById('integrator-val');
const debouncedFlag = document.getElementById('debounced-flag');
const typingTester = document.getElementById('typing-tester');
const clearTxtBtn = document.getElementById('clear-txt-btn');
const copyTxtBtn = document.getElementById('copy-txt-btn');
const consoleLogs = document.getElementById('console-logs');
const pauseConsoleBtn = document.getElementById('pause-console-btn');
const clearConsoleBtn = document.getElementById('clear-console-btn');
const sdaFlow = document.getElementById('sda-flow');
const sclFlow = document.getElementById('scl-flow');

// State Cards
const cardBase = document.getElementById('layer-base-card');
const cardLower = document.getElementById('layer-lower-card');
const cardRaise = document.getElementById('layer-raise-card');
const statusBase = document.getElementById('layer-base-status');
const statusLower = document.getElementById('layer-lower-status');
const statusRaise = document.getElementById('layer-raise-status');

// Canvas Settings
const canvas = document.getElementById('scope-canvas');
const ctx = canvas.getContext('2d');
let canvasWidth = canvas.parentElement.clientWidth;
let canvasHeight = canvas.parentElement.clientHeight;
canvas.width = canvasWidth;
canvas.height = canvasHeight;

// Simulation State Variables
let pollingIntervalMs = 5; // Polling loop speed in ms
let bounceIntensity = 4; // Bouncing noise levels (0 = None, 8 = High)
let currentLayer = 'base'; // base, lower, raise
let isConsolePaused = false;
let simulationTimer = null;
let currentActiveRow = 0; // Row being scanned [0..3]
let keysPressedMap = {}; // KeyID -> boolean (physically down)
let activeKeyForOscilloscope = null; // KeyID of key currently plotted on scope
let keysDebounceCounters = {}; // KeyID -> integer counter [0..5]
let keysDebouncedState = {}; // KeyID -> boolean (clean state)

// Scope History Buffer
const scopeHistoryLimit = 200;
let scopeHistory = []; // Array of { raw, integrator, debounced }

// Initialize historical values
for (let i = 0; i < scopeHistoryLimit; i++) {
    scopeHistory.push({ raw: 0, integrator: 0, debounced: 0 });
}

// Map keycode translations for typewriter output
function getVirtualHIDChar(keyChar) {
    if (keyChar === 'SPC') return ' ';
    if (keyChar === 'ENT') return '\n';
    if (['ESC', 'CTRL', 'SHIFT', 'ALT', 'GUI', 'LWR', 'RSE', 'TAB', 'BKSP', 'DEL', 'UP', 'DOWN', 'LEFT', 'RIGHT', 'CAPS', 'TRNS', 'F1', 'F2', 'F3', 'F4', 'F5', 'F6', 'F7', 'F8', 'F9', 'F10', 'F11', 'F12'].includes(keyChar)) {
        return ''; // Don't write modifiers or arrows directly
    }
    return keyChar;
}

// Add logs to the debug console
function logToConsole(tag, message) {
    if (isConsolePaused) return;
    
    const now = new Date();
    const timeStr = now.toTimeString().split(' ')[0] + '.' + String(now.getMilliseconds()).padStart(3, '0');
    
    const row = document.createElement('div');
    row.className = 'console-log-row';
    
    let tagClass = 'log-tag-sys';
    if (tag === 'ProMini') tagClass = 'log-tag-mcu-a';
    if (tag === 'Pico') tagClass = 'log-tag-mcu-b';
    
    row.innerHTML = `<span class="log-time">[${timeStr}]</span> <span class="${tagClass}">[${tag}]</span> <span>${message}</span>`;
    
    consoleLogs.appendChild(row);
    consoleLogs.scrollTop = consoleLogs.scrollHeight;
    
    // Cap log buffer size
    while (consoleLogs.children.length > 100) {
        consoleLogs.removeChild(consoleLogs.firstChild);
    }
}

// Generate the Keyboard Grid UI
function createKeyboardGrids() {
    leftGrid.innerHTML = '';
    rightGrid.innerHTML = '';
    
    for (let r = 0; r < ROWS; r++) {
        for (let c = 0; c < COLS_PER_HALF; c++) {
            // Left Half Key
            const leftKey = document.createElement('div');
            leftKey.className = 'keycap';
            leftKey.dataset.side = 'left';
            leftKey.dataset.row = r;
            leftKey.dataset.col = c;
            leftKey.id = `key-l-${r}-${c}`;
            leftGrid.appendChild(leftKey);
            
            // Right Half Key
            const rightKey = document.createElement('div');
            rightKey.className = 'keycap';
            rightKey.dataset.side = 'right';
            rightKey.dataset.row = r;
            rightKey.dataset.col = c;
            rightKey.id = `key-r-${r}-${c}`;
            rightGrid.appendChild(rightKey);
            
            // Setup events
            setupKeyEvents(leftKey);
            setupKeyEvents(rightKey);
        }
    }
    updateKeyLabels();
}

// Set text inside the keys depending on active layer
function updateKeyLabels() {
    document.querySelectorAll('.keycap').forEach(key => {
        const side = key.dataset.side;
        const r = parseInt(key.dataset.row);
        const c = parseInt(key.dataset.col);
        
        let label = KEYMAP_LABELS[currentLayer][side][r][c];
        
        // Translate layer transparency
        if (label === 'TRNS') {
            label = KEYMAP_LABELS['base'][side][r][c];
            key.classList.add('transparent-fallback');
        } else {
            key.classList.remove('transparent-fallback');
        }
        
        key.textContent = label;
    });
}

// Mouse/Touch simulated switch contacts
function setupKeyEvents(keyEl) {
    const keyId = keyEl.id;
    keysPressedMap[keyId] = false;
    keysDebounceCounters[keyId] = 0;
    keysDebouncedState[keyId] = false;
    
    const triggerPress = (e) => {
        e.preventDefault();
        keysPressedMap[keyId] = true;
        activeKeyForOscilloscope = keyId;
        keyEl.classList.add('physical-pressed');
        
        const sideText = keyEl.dataset.side === 'left' ? 'Left' : 'Right';
        targetKeyDisplay.textContent = `${sideText} R${keyEl.dataset.row} C${keyEl.dataset.col} [${keyEl.textContent}]`;
        
        logToConsole(keyEl.dataset.side === 'left' ? 'ProMini' : 'Pico', `Switch closed physically on Key R${keyEl.dataset.row} C${keyEl.dataset.col}`);
    };
    
    const triggerRelease = (e) => {
        e.preventDefault();
        keysPressedMap[keyId] = false;
        keyEl.classList.remove('physical-pressed');
        logToConsole(keyEl.dataset.side === 'left' ? 'ProMini' : 'Pico', `Switch opened physically on Key R${keyEl.dataset.row} C${keyEl.dataset.col}`);
    };
    
    keyEl.addEventListener('mousedown', triggerPress);
    keyEl.addEventListener('mouseup', triggerRelease);
    keyEl.addEventListener('mouseleave', triggerRelease);
    
    keyEl.addEventListener('touchstart', triggerPress);
    keyEl.addEventListener('touchend', triggerRelease);
}

// Simulate physical switch contact bounce
function getRawSwitchStateWithBounce(keyId) {
    const isDown = keysPressedMap[keyId];
    
    if (bounceIntensity === 0) return isDown ? 1 : 0;
    
    // To simulate a bounce, we look at how recently the state was toggled.
    // We add a random factor if within the "bouncing window"
    if (isDown) {
        // High likelihood of returning 1, but occasional transient 0s
        return Math.random() < (0.95 - (bounceIntensity * 0.05)) ? 1 : 0;
    } else {
        // High likelihood of returning 0, but occasional transient 1s
        return Math.random() < (0.95 - (bounceIntensity * 0.05)) ? 0 : 1;
    }
}

// Primary MCU firmware cycle simulator loop
function runFirmwareCycle() {
    // 1. Scan rows sequentially (Row-polling indicator animation)
    document.querySelectorAll('.keycap.poll-pulsed').forEach(el => el.classList.remove('poll-pulsed'));
    
    // Highlight currently polled row
    document.querySelectorAll(`.keycap[data-row="${currentActiveRow}"]`).forEach(el => {
        el.classList.add('poll-pulsed');
    });
    
    let leftHandChanged = false;
    let rightHandChanged = false;
    
    // 2. Scan and Debounce keys for the current active row
    for (let c = 0; c < COLS_PER_HALF; c++) {
        // --- Left Hand (Arduino Pro Mini) ---
        const leftKeyId = `key-l-${currentActiveRow}-${c}`;
        const rawLeft = keysPressedMap[leftKeyId] ? getRawSwitchStateWithBounce(leftKeyId) : 0;
        const prevDebLeft = keysDebouncedState[leftKeyId];
        
        // Integrator debounce algorithm
        if (rawLeft === 1) {
            if (keysDebounceCounters[leftKeyId] < 5) keysDebounceCounters[leftKeyId]++;
        } else {
            if (keysDebounceCounters[leftKeyId] > 0) keysDebounceCounters[leftKeyId]--;
        }
        
        if (keysDebounceCounters[leftKeyId] === 5) {
            keysDebouncedState[leftKeyId] = true;
        } else if (keysDebounceCounters[leftKeyId] === 0) {
            keysDebouncedState[leftKeyId] = false;
        }
        
        if (keysDebouncedState[leftKeyId] !== prevDebLeft) {
            leftHandChanged = true;
            const keyEl = document.getElementById(leftKeyId);
            if (keysDebouncedState[leftKeyId]) {
                keyEl.classList.add('active-base');
                logToConsole('ProMini', `Key [${keyEl.textContent}] debounced -> PRESSED`);
            } else {
                keyEl.classList.remove('active-base');
                logToConsole('ProMini', `Key [${keyEl.textContent}] debounced -> RELEASED`);
            }
        }
        
        // --- Right Hand (RP2040 Pico) ---
        const rightKeyId = `key-r-${currentActiveRow}-${c}`;
        const rawRight = keysPressedMap[rightKeyId] ? getRawSwitchStateWithBounce(rightKeyId) : 0;
        const prevDebRight = keysDebouncedState[rightKeyId];
        
        // Integrator debounce algorithm
        if (rawRight === 1) {
            if (keysDebounceCounters[rightKeyId] < 5) keysDebounceCounters[rightKeyId]++;
        } else {
            if (keysDebounceCounters[rightKeyId] > 0) keysDebounceCounters[rightKeyId]--;
        }
        
        if (keysDebounceCounters[rightKeyId] === 5) {
            keysDebouncedState[rightKeyId] = true;
        } else if (keysDebounceCounters[rightKeyId] === 0) {
            keysDebouncedState[rightKeyId] = false;
        }
        
        if (keysDebouncedState[rightKeyId] !== prevDebRight) {
            rightHandChanged = true;
            const keyEl = document.getElementById(rightKeyId);
            if (keysDebouncedState[rightKeyId]) {
                keyEl.classList.add('active-base');
                logToConsole('Pico', `Key [${keyEl.textContent}] debounced -> PRESSED`);
            } else {
                keyEl.classList.remove('active-base');
                logToConsole('Pico', `Key [${keyEl.textContent}] debounced -> RELEASED`);
            }
        }
    }
    
    // 3. I2C packet simulation trigger
    // Every poll tick, the Pico master requests data from the Pro Mini slave
    if (currentActiveRow === 3) {
        animateI2CBusTransmission();
        logToConsole('Pico', `I2C Read Request: Reading 6 bytes from Slave 0x5F`);
    }
    
    // 4. Resolve layers and HID reports
    resolveLayersAndHID();
    
    // 5. Update Oscilloscope traces
    updateOscilloscopeTraces();
    
    // Advance active row
    currentActiveRow = (currentActiveRow + 1) % ROWS;
}

// Spark glowing flow animation down SDA and SCL buses
function animateI2CBusTransmission() {
    sdaFlow.classList.remove('running');
    sclFlow.classList.remove('running');
    void sdaFlow.offsetWidth; // Trigger reflow
    sdaFlow.classList.add('running');
    sclFlow.classList.add('running');
}

// Compute active layer and send scancodes to virtual typetester
function resolveLayersAndHID() {
    // Check Layer switch keys: 
    // Left Lower Key is: key-l-3-3 (LWR)
    // Right Raise Key is: key-r-3-6 (RSE)
    const lowerActive = keysDebouncedState['key-l-3-3'];
    const raiseActive = keysDebouncedState['key-r-3-6'];
    
    let newLayer = 'base';
    if (lowerActive) {
        newLayer = 'lower';
    } else if (raiseActive) {
        newLayer = 'raise';
    }
    
    if (newLayer !== currentLayer) {
        currentLayer = newLayer;
        updateKeyLabels();
        
        // Update layer status cards
        cardBase.classList.remove('active');
        cardLower.classList.remove('active');
        cardRaise.classList.remove('active');
        statusBase.classList.remove('active');
        statusLower.classList.remove('active');
        statusRaise.classList.remove('active');
        
        statusBase.textContent = 'INACTIVE';
        statusLower.textContent = 'INACTIVE';
        statusRaise.textContent = 'INACTIVE';
        
        if (currentLayer === 'base') {
            cardBase.classList.add('active');
            statusBase.classList.add('active');
            statusBase.textContent = 'ACTIVE';
        } else if (currentLayer === 'lower') {
            cardLower.classList.add('active');
            statusLower.classList.add('active');
            statusLower.textContent = 'ACTIVE';
            
            // Adjust key colors visually for visual hierarchy
            document.querySelectorAll('.keycap').forEach(el => el.classList.remove('active-rse'));
            document.getElementById('key-l-3-3').classList.add('active-lwr');
        } else if (currentLayer === 'raise') {
            cardRaise.classList.add('active');
            statusRaise.classList.add('active');
            statusRaise.textContent = 'ACTIVE';
            
            document.querySelectorAll('.keycap').forEach(el => el.classList.remove('active-lwr'));
            document.getElementById('key-r-3-6').classList.add('active-rse');
        }
        
        logToConsole('Pico', `Layer changed to: ${currentLayer.toUpperCase()}`);
    }
    
    // Check if new keys are debounced pressed to write to output
    // We scan keys pressed in base mapping, translate, and type
    document.querySelectorAll('.keycap').forEach(key => {
        const id = key.id;
        const pressedNow = keysDebouncedState[id];
        
        if (pressedNow && !key.dataset.typed) {
            key.dataset.typed = 'true';
            
            const side = key.dataset.side;
            const r = parseInt(key.dataset.row);
            const c = parseInt(key.dataset.col);
            const activeChar = KEYMAP_LABELS[currentLayer][side][r][c];
            
            if (activeChar !== 'TRNS' && activeChar !== 'LWR' && activeChar !== 'RSE') {
                const textChar = getVirtualHIDChar(activeChar);
                if (textChar) {
                    typingTester.value += textChar;
                    logToConsole('Pico', `USB HID Out: Keystroke report [${activeChar}] sent`);
                } else if (activeChar === 'BKSP') {
                    typingTester.value = typingTester.value.slice(0, -1);
                    logToConsole('Pico', `USB HID Out: Keystroke report [BACKSPACE] sent`);
                }
            }
        } else if (!pressedNow && key.dataset.typed) {
            key.removeAttribute('data-typed');
        }
    });
}

// Manage logical scope charts
function updateOscilloscopeTraces() {
    let rawVal = 0;
    let intVal = 0;
    let debVal = 0;
    
    if (activeKeyForOscilloscope && keysPressedMap[activeKeyForOscilloscope] !== undefined) {
        const isDown = keysPressedMap[activeKeyForOscilloscope];
        rawVal = isDown ? getRawSwitchStateWithBounce(activeKeyForOscilloscope) : 0;
        intVal = keysDebounceCounters[activeKeyForOscilloscope];
        debVal = keysDebouncedState[activeKeyForOscilloscope] ? 1 : 0;
        
        // Update control panel stats
        integratorFill.style.width = `${(intVal / 5) * 100}%`;
        integratorVal.textContent = `${intVal} / 5`;
        
        if (debVal === 1) {
            debouncedFlag.textContent = 'ON';
            debouncedFlag.className = 'signal-flag flag-on';
            integratorFill.style.backgroundColor = 'var(--green)';
        } else {
            debouncedFlag.textContent = 'OFF';
            debouncedFlag.className = 'signal-flag flag-off';
            integratorFill.style.backgroundColor = 'var(--cyan)';
        }
    } else {
        targetKeyDisplay.textContent = 'None';
        integratorFill.style.width = `0%`;
        integratorVal.textContent = `0 / 5`;
        debouncedFlag.textContent = 'OFF';
        debouncedFlag.className = 'signal-flag flag-off';
    }
    
    // Append to scope history queue
    scopeHistory.push({
        raw: rawVal,
        integrator: intVal,
        debounced: debVal
    });
    
    if (scopeHistory.length > scopeHistoryLimit) {
        scopeHistory.shift();
    }
    
    drawOscilloscope();
}

// Draw the traces onto HTML5 Canvas
function drawOscilloscope() {
    ctx.clearRect(0, 0, canvasWidth, canvasHeight);
    
    // Draw grid lines
    ctx.strokeStyle = 'rgba(255, 255, 255, 0.05)';
    ctx.lineWidth = 1;
    
    // Horizontal lines
    for (let y = 0; y < canvasHeight; y += canvasHeight / 4) {
        ctx.beginPath();
        ctx.moveTo(0, y);
        ctx.lineTo(canvasWidth, y);
        ctx.stroke();
    }
    
    // Vertical lines
    for (let x = 0; x < canvasWidth; x += canvasWidth / 10) {
        ctx.beginPath();
        ctx.moveTo(x, 0);
        ctx.lineTo(x, canvasHeight);
        ctx.stroke();
    }
    
    const step = canvasWidth / scopeHistoryLimit;
    
    // Plot Raw Switched Contact (Orange)
    ctx.strokeStyle = 'var(--orange)';
    ctx.lineWidth = 1.5;
    ctx.beginPath();
    for (let i = 0; i < scopeHistory.length; i++) {
        const x = i * step;
        // Map 0 -> Height - 10, 1 -> 40
        const y = scopeHistory[i].raw === 1 ? 30 : canvasHeight - 20;
        if (i === 0) ctx.moveTo(x, y);
        else ctx.lineTo(x, y);
    }
    ctx.stroke();
    
    // Plot Integrator Counter (Cyan)
    ctx.strokeStyle = 'var(--cyan)';
    ctx.lineWidth = 2;
    ctx.beginPath();
    for (let i = 0; i < scopeHistory.length; i++) {
        const x = i * step;
        // Map [0..5] -> [Height - 20..30]
        const count = scopeHistory[i].integrator;
        const y = (canvasHeight - 20) - (count / 5) * (canvasHeight - 50);
        if (i === 0) ctx.moveTo(x, y);
        else ctx.lineTo(x, y);
    }
    ctx.stroke();
    
    // Plot Final Debounced Output (Green)
    ctx.strokeStyle = 'var(--green)';
    ctx.lineWidth = 2.5;
    ctx.beginPath();
    for (let i = 0; i < scopeHistory.length; i++) {
        const x = i * step;
        const y = scopeHistory[i].debounced === 1 ? 25 : canvasHeight - 15;
        if (i === 0) ctx.moveTo(x, y);
        else ctx.lineTo(x, y);
    }
    ctx.stroke();
}

// Adjust virtual polling intervals
function updateSimulationInterval() {
    if (simulationTimer) clearInterval(simulationTimer);
    simulationTimer = setInterval(runFirmwareCycle, pollingIntervalMs);
}

// Setup User Interface Sliders & Buttons
function setupControls() {
    pollSlider.addEventListener('input', (e) => {
        const val = parseInt(e.target.value);
        pollVal.textContent = `${val} Hz`;
        pollingIntervalMs = 1000 / val;
        updateSimulationInterval();
    });
    
    bounceSlider.addEventListener('input', (e) => {
        const val = parseInt(e.target.value);
        bounceIntensity = val;
        let text = 'Medium';
        if (val === 0) text = 'None (Perfect)';
        else if (val <= 2) text = 'Low';
        else if (val <= 5) text = 'Medium';
        else text = 'High (Corrupt)';
        bounceVal.textContent = text;
    });
    
    clearTxtBtn.addEventListener('click', () => {
        typingTester.value = '';
    });
    
    copyTxtBtn.addEventListener('click', () => {
        typingTester.select();
        document.execCommand('copy');
        copyTxtBtn.textContent = 'Copied!';
        setTimeout(() => {
            copyTxtBtn.textContent = 'Copy Text';
        }, 1500);
    });
    
    clearConsoleBtn.addEventListener('click', () => {
        consoleLogs.innerHTML = '';
    });
    
    pauseConsoleBtn.addEventListener('click', () => {
        isConsolePaused = !isConsolePaused;
        pauseConsoleBtn.textContent = isConsolePaused ? 'Resume' : 'Pause';
    });
    
    // Handle Window Resize for Scope Canvas
    window.addEventListener('resize', () => {
        canvasWidth = canvas.parentElement.clientWidth;
        canvasHeight = canvas.parentElement.clientHeight;
        canvas.width = canvasWidth;
        canvas.height = canvasHeight;
    });
}

// Main execution initialization
function init() {
    createKeyboardGrids();
    setupControls();
    logToConsole('System', 'Keyboard Firmware simulator initialized.');
    logToConsole('System', 'AVR core running at 16MHz. RP2040 core running at 125MHz.');
    updateSimulationInterval();
}

init();
