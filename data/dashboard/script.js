const socket = new WebSocket(`ws://${window.location.host}/ws`);

const statusElement = document.getElementById("status");
const accelerometerStatusElement = document.getElementById("accelerometer-status");
const shakeElement = document.getElementById("shake-status");
const tiltElement = document.getElementById("tilt-direction");
const displayCanvas = document.getElementById("chip8-display");
const displayContext = displayCanvas.getContext("2d");

socket.addEventListener("open", () => {
    statusElement.textContent = "Connected";
    statusElement.className = "connected";
});

socket.addEventListener("close", () => {
    statusElement.textContent = "Disconnected";
    statusElement.className = "";
});

socket.addEventListener("error", (error) => {
    statusElement.textContent = "Connection error";
    statusElement.className = "error";
    console.error("WebSocket error:", error);
});

socket.addEventListener("message", (event) => {
    try {
        const state = JSON.parse(event.data);
        updateDashboard(state);
    } catch (error) {
        console.error("Could not parse dashboard message:", error, event.data);
    }
});

function updateDashboard(state) {
    updateDisplay(state.screen);
    updateKeys(state.keys);
    updateAccelerometerStatus(state.accelerometer_enabled);
    updateTilt(state.direction);
    updateShake(state.shake);
}

function updateDisplay(screen) {
    if (typeof screen !== "string" || screen.length !== displayCanvas.width * displayCanvas.height) return;

    const image = displayContext.createImageData(displayCanvas.width, displayCanvas.height);
    for (let index = 0; index < screen.length; index++) {
        const pixelOffset = index * 4;
        if (screen[index] === "1") {
            image.data[pixelOffset] = 0;
            image.data[pixelOffset + 1] = 255;
            image.data[pixelOffset + 2] = 0;
        } else {
            image.data[pixelOffset] = 30;
            image.data[pixelOffset + 1] = 30;
            image.data[pixelOffset + 2] = 30;
        }
        image.data[pixelOffset + 3] = 255;
    }
    displayContext.putImageData(image, 0, 0);
}

function updateAccelerometerStatus(enabled) {
    if (!accelerometerStatusElement || typeof enabled !== "boolean") return;

    accelerometerStatusElement.textContent = enabled ? "ON" : "OFF";
    accelerometerStatusElement.classList.toggle("enabled", enabled);
    accelerometerStatusElement.classList.toggle("disabled", !enabled);
}

function updateKeys(keys) {
    if (!Array.isArray(keys)) return;

    for (let index = 0; index < keys.length; index++) {
        const keyName = index.toString(16).toUpperCase();
        const keyElement = document.getElementById("key-" + keyName);

        if (keyElement) keyElement.classList.toggle("active", keys[index]);
    }
}

function updateTilt(direction) {
    if (!tiltElement || !direction) return;

    const activeDirections = [];

    if (direction.up) activeDirections.push("UP");
    if (direction.down) activeDirections.push("DOWN");
    if (direction.left) activeDirections.push("LEFT");
    if (direction.right) activeDirections.push("RIGHT");

    tiltElement.textContent = activeDirections.join(" + ") || "CENTER";
}

function updateShake(detected) {
    if (!shakeElement) return;

    shakeElement.textContent = detected ? "Shake detected" : "No shake detected";
    shakeElement.classList.toggle("is-detected", detected);
}