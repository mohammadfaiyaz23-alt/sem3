const size = 5;
let landingQueue = [];
let takeoffStack = [];
let emergencyQueue = [];

// Functions to manage plane requests
function requestLanding() {
    const planeID = document.getElementById("planeID").value;
    if (!planeID) {
        alert("Please enter a plane ID.");
        return;
    }
    
    if (landingQueue.length < size) {
        landingQueue.push(planeID);
        updateLandingQueue();
        alert(`Plane ${planeID} added to landing queue.`);
    } else {
        alert("Landing queue is full, plane cannot land right now.");
    }
}

function requestTakeoff() {
    const planeID = document.getElementById("planeID").value;
    if (!planeID) {
        alert("Please enter a plane ID.");
        return;
    }

    if (takeoffStack.length < size) {
        takeoffStack.push(planeID);
        updateTakeoffStack();
        alert(`Plane ${planeID} added to takeoff stack.`);
    } else {
        alert("Takeoff stack is full, plane cannot take off right now.");
    }
}

function requestEmergencyLanding() {
    const planeID = document.getElementById("planeID").value;
    if (!planeID) {
        alert("Please enter a plane ID.");
        return;
    }

    if (emergencyQueue.length < size) {
        emergencyQueue.push(planeID);
        updateEmergencyQueue();
        alert(`Plane ${planeID} added to emergency landing queue.`);
    } else {
        alert("Emergency landing queue is full.");
    }
}

// Functions to simulate landing and takeoff
function landPlane() {
    if (emergencyQueue.length > 0) {
        const planeID = emergencyQueue.shift();
        updateEmergencyQueue();
        alert(`Plane ${planeID} is emergency landing.`);
    } else if (landingQueue.length > 0) {
        const planeID = landingQueue.shift();
        updateLandingQueue();
        alert(`Plane ${planeID} is landing.`);
    } else {
        alert("No planes waiting to land.");
    }
}

function takeoffPlane() {
    if (takeoffStack.length > 0) {
        const planeID = takeoffStack.pop();
        updateTakeoffStack();
        alert(`Plane ${planeID} is taking off.`);
    } else {
        alert("No planes waiting to take off.");
    }
}

// Functions to update the queue display
function updateLandingQueue() {
    const landingQueueDisplay = document.getElementById("landingQueue");
    if (landingQueue.length > 0) {
        landingQueueDisplay.textContent = landingQueue.join(", ");
    } else {
        landingQueueDisplay.textContent = "No planes in the landing queue.";
    }
}

function updateTakeoffStack() {
    const takeoffStackDisplay = document.getElementById("takeoffStack");
    if (takeoffStack.length > 0) {
        takeoffStackDisplay.textContent = takeoffStack.join(", ");
    } else {
        takeoffStackDisplay.textContent = "No planes in the takeoff stack.";
    }
}

function updateEmergencyQueue() {
    const emergencyQueueDisplay = document.getElementById("emergencyQueue");
    if (emergencyQueue.length > 0) {
        emergencyQueueDisplay.textContent = emergencyQueue.join(", ");
    } else {
        emergencyQueueDisplay.textContent = "No planes in the emergency queue.";
    }
}
