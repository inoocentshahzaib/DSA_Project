#include "vehicle_system.h"

void Vehicle::display() const {
    cout << "ID: " << id << " | Brand: " << brand
         << " | Price: " << price << " Lakh | Fuel: " << fuelType
         << " | Mileage: " << mileage << " km/l\n";
}

// CustomHashMap Implementation
CustomHashMap::CustomHashMap() {
    for (int i = 0; i < BUCKET_SIZE; i++) hashTable[i] = nullptr;
}

void CustomHashMap::insert(Vehicle v) {
    int index = hashFunction(v.id);
    Node* newNode = new Node(v);
    newNode->next = hashTable[index];
    hashTable[index] = newNode;
}

Vehicle* CustomHashMap::search(int id) {
    int index = hashFunction(id);
    Node* temp = hashTable[index];
    while (temp != nullptr) {
        if (temp->data.id == id) return &(temp->data);
        temp = temp->next;
    }
    return nullptr;
}

void CustomHashMap::remove(int id) {
    int index = hashFunction(id);
    Node* temp = hashTable[index];
    Node* prev = nullptr;
    while (temp != nullptr && temp->data.id != id) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == nullptr) return;
    if (prev == nullptr) hashTable[index] = temp->next;
    else prev->next = temp->next;
    delete temp;
}

// RecommendationPriorityQueue Implementation
void RecommendationPriorityQueue::heapifyUp(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (heap[index].mileage > heap[parent].mileage) {
            swap(heap[index], heap[parent]);
            index = parent;
        } else break;
    }
}

void RecommendationPriorityQueue::push(Vehicle v) {
    if (size >= 50) return;
    heap[size] = v;
    heapifyUp(size);
    size++;
}

void RecommendationPriorityQueue::displayTopRecommendations() {
    if (size == 0) return;
    cout << "\n--- TOP RECOMMENDED VEHICLES (Sorted by Best Efficiency Heap) ---\n";
    for (int i = 0; i < size; i++) {
        cout << "[Rank " << i + 1 << "] ";
        heap[i].display();
    }
}

// VehicleSystem Implementation
void VehicleSystem::recursiveClear(Node* node) {
    if (node == nullptr) return;
    recursiveClear(node->next);
    delete node;
}

VehicleSystem::~VehicleSystem() {
    recursiveClear(head);
}

void VehicleSystem::addVehicle(int id, string brand, double price, string fuel, double mileage) {
    if (idMap.search(id) != nullptr) return;
    Vehicle newCar(id, brand, price, fuel, mileage);
    Node* newNode = new Node(newCar);
    newNode->next = head;
    head = newNode;
    idMap.insert(newCar);
    totalCount++;
}

bool VehicleSystem::deleteVehicle(int id) {
    Node* temp = head;
    Node* prev = nullptr;
    while (temp != nullptr && temp->data.id != id) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == nullptr) return false;
    if (prev == nullptr) head = temp->next;
    else prev->next = temp->next;

    idMap.remove(id);
    delete temp;
    totalCount--;
    return true;
}

void VehicleSystem::viewInventory() {
    if (!head) return;
    Node* temp = head;
    while (temp != nullptr) {
        temp->data.display();
        temp = temp->next;
    }
}

Vehicle* VehicleSystem::fastSearchByID(int id) {
    return idMap.search(id);
}

// Allocates dynamic array with all records in the Linked List
int VehicleSystem::getAllVehicles(Vehicle*& outArray) {
    outArray = new Vehicle[totalCount];
    Node* temp = head;
    int index = 0;
    while(temp != nullptr) {
        outArray[index++] = temp->data;
        temp = temp->next;
    }
    return totalCount;
}

// Generates dynamic array matching basic search criteria
int VehicleSystem::getFilteredVehicles(double maxBudget, string preferredFuel, Vehicle*& outArray) {
    Vehicle* tempWorkspace = new Vehicle[totalCount];
    int matchCount = 0;
    Node* temp = head;
    while (temp != nullptr) {
        if (temp->data.price <= maxBudget && temp->data.fuelType == preferredFuel) {
            tempWorkspace[matchCount++] = temp->data;
        }
        temp = temp->next;
    }
    outArray = tempWorkspace;
    return matchCount;
}

// Core Algorithmic Functions
void merge(Vehicle arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    Vehicle* L = new Vehicle[n1];
    Vehicle* R = new Vehicle[n2];
    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];
    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i].price <= R[j].price) arr[k++] = L[i++];
        else arr[k++] = R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
    delete[] L; delete[] R;
}

void mergeSort(Vehicle arr[], int left, int right) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    mergeSort(arr, left, mid);
    mergeSort(arr, mid + 1, right);
    merge(arr, left, mid, right);
}

int binarySearchByPrice(Vehicle arr[], int size, double targetPrice) {
    int low = 0, high = size - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid].price == targetPrice) return mid;
        if (arr[mid].price < targetPrice) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}