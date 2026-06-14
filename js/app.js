const BACKEND_URL = "/api";

async function processDsaPipeline(event) {
    if (event) event.preventDefault();

    const budget = parseFloat(document.getElementById('budgetInput').value) || 0;
    const fuel = document.getElementById('fuelInput').value;

    const sortBox = document.getElementById('mergeSortWorkspace');
    const heapBox = document.getElementById('maxHeapWorkspace');

    sortBox.innerHTML = '<div class="empty-state"><div class="empty-icon">⏳</div><div>Querying & sorting...</div></div>';
    heapBox.innerHTML = '<div class="empty-state"><div class="empty-icon">⏳</div><div>Building heap structure...</div></div>';

    try {
        let response = await fetch(`${BACKEND_URL}/recommend`, {
            method: 'POST',
            headers: { 'Content-Type': 'application/json' },
            body: JSON.stringify({ budget, fuel })
        });
        let data = await response.json();

        let sortCards = "";
        if (data.sorted && data.sorted.length > 0) {
            data.sorted.forEach(car => {
                sortCards += `
                <div class="vehicle-card">
                    <div class="d-flex justify-content-between align-items-center">
                        <span class="v-name">${car.brand}</span>
                        <span class="v-price">₹${car.price} Lakh</span>
                    </div>
                    <div class="v-meta">
                        <span>ID #${car.id}</span>
                        <span class="sep">|</span>
                        <span>${car.fuelType}</span>
                        <span class="sep">|</span>
                        <span>${car.mileage} km/l</span>
                    </div>
                </div>`;
            });
        } else {
            sortCards = '<div class="empty-state"><div class="empty-icon">🔍</div><div>No vehicles match your filter criteria.</div></div>';
        }
        sortBox.innerHTML = sortCards;

        let heapCards = "";
        if (data.heap && data.heap.length > 0) {
            data.heap.forEach((car, pos) => {
                heapCards += `
                <div class="vehicle-card">
                    <div class="d-flex align-items-center">
                        <span class="heap-idx">${pos + 1}</span>
                        <div class="flex-grow-1">
                            <div class="d-flex justify-content-between align-items-center">
                                <span class="v-name">${car.brand}</span>
                                <span style="color:#10b981;font-weight:600;font-size:0.85rem;">${car.mileage} km/l</span>
                            </div>
                            <div class="v-meta">
                                <span>ID #${car.id}</span>
                                <span class="sep">|</span>
                                <span>${car.fuelType}</span>
                                <span class="sep">|</span>
                                <span>₹${car.price} Lakh</span>
                            </div>
                        </div>
                    </div>
                </div>`;
            });
        } else {
            heapCards = '<div class="empty-state"><div class="empty-icon">📊</div><div>No vehicles to rank.</div></div>';
        }
        heapBox.innerHTML = heapCards;

    } catch (error) {
        sortBox.innerHTML = '<div class="empty-state"><div class="empty-icon" style="color:#ef4444;">⚠️</div><div style="color:#ef4444;">Connection failed. Is the server running?</div></div>';
        heapBox.innerHTML = '<div class="empty-state"><div class="empty-icon" style="color:#ef4444;">⚠️</div><div style="color:#ef4444;">Connection failed. Is the server running?</div></div>';
    }
}

async function sendAddPayload(event) {
    if (event) event.preventDefault();

    const payload = {
        id: parseInt(document.getElementById('carId').value),
        brand: document.getElementById('carBrand').value,
        price: parseFloat(document.getElementById('carPrice').value),
        fuel: document.getElementById('carFuel').value,
        mileage: parseFloat(document.getElementById('carMileage').value)
    };

    try {
        let res = await fetch(`${BACKEND_URL}/admin/add`, {
            method: 'POST',
            headers: { 'Content-Type': 'application/json' },
            body: JSON.stringify(payload)
        });
        let status = await res.json();
        if (status.success) {
            alert("Vehicle added successfully!");
            window.location.href = "/recommend.html";
        }
    } catch (e) {
        alert("Failed to add vehicle. Is the server running?");
    }
}

async function sendDeletePayload(event) {
    if (event) event.preventDefault();

    const id = document.getElementById('dropId').value;
    const feedback = document.getElementById('operationFeedbackAlert');
    if (!id) return;

    feedback.classList.remove('d-none', 'alert-success-custom', 'alert-danger-custom');
    feedback.className = 'alert-custom';
    feedback.textContent = "Processing...";

    try {
        let res = await fetch(`${BACKEND_URL}/admin/delete/${id}`, { method: 'DELETE' });
        let status = await res.json();

        if (status.success) {
            feedback.classList.add('alert-success-custom');
            feedback.style.background = 'rgba(16,185,129,0.1)';
            feedback.style.color = '#10b981';
            feedback.textContent = `Vehicle #${id} deleted successfully.`;
        } else {
            feedback.classList.add('alert-danger-custom');
            feedback.style.background = 'rgba(239,68,68,0.1)';
            feedback.style.color = '#ef4444';
            feedback.textContent = `Vehicle #${id} not found.`;
        }
    } catch (err) {
        feedback.classList.add('alert-danger-custom');
        feedback.style.background = 'rgba(239,68,68,0.1)';
        feedback.style.color = '#ef4444';
        feedback.textContent = "Connection failed. Is the server running?";
    }
}
