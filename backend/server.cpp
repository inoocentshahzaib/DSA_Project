#include "crow.h"
// 1. MUST INCLUDE THE CORS MIDDLEWARE COMPONENT HERE
#include "crow/middlewares/cors.h"
#include "vehicle_system.h"

VehicleSystem systemInstance;

int main() {
    // 2. DEFINE APP CONTAINER ENFORCED WITH THE CORS HOOK HANDLER RULE
    crow::App<crow::CORSHandler> app;

    // 3. CONFIGURE GLOBAL CROSS-ORIGIN PATH ACCESS PRIVILEGES
    auto& cors = app.get_middleware<crow::CORSHandler>();
    cors
      .global()
      .headers("Content-Type", "Authorization")
      .methods("POST"_method, "GET"_method, "DELETE"_method)
      .origin("*"); // Opens a clear pipe for local file:/// browser tabs

    // Load static mockup data to prevent starting with an empty view
    systemInstance.addVehicle(101, "Suzuki Alto", 23.5, "Petrol", 22.0);
    systemInstance.addVehicle(102, "Toyota Aqua", 45.0, "Hybrid", 24.5);
    systemInstance.addVehicle(103, "Honda Civic", 85.0, "Petrol", 14.0);
    systemInstance.addVehicle(104, "Hyundai Elantra", 70.0, "Petrol", 12.5);
    systemInstance.addVehicle(105, "Honda Vezel", 55.0, "Hybrid", 20.0);

    // 1. GET ALL VEHICLES FROM LINKED LIST
    CROW_ROUTE(app, "/api/vehicles").methods("GET"_method)([](){
        Vehicle* dataArray = nullptr;
        int size = systemInstance.getAllVehicles(dataArray);
        
        crow::json::wvalue responseJson = crow::json::wvalue::list();
        for(int i = 0; i < size; i++) {
            responseJson[i]["id"] = dataArray[i].id;
            responseJson[i]["brand"] = dataArray[i].brand;
            responseJson[i]["price"] = dataArray[i].price;
            responseJson[i]["fuelType"] = dataArray[i].fuelType;
            responseJson[i]["mileage"] = dataArray[i].mileage;
        }
        delete[] dataArray;
        return crow::response(responseJson);
    });

    // 2. GET SINGLE VEHICLE VIA O(1) HASH MAP SLOTS
    CROW_ROUTE(app, "/api/vehicle/<int>").methods("GET"_method)([](int id){
        Vehicle* carPtr = systemInstance.fastSearchByID(id);
        crow::json::wvalue result;
        if (carPtr != nullptr) {
            result["found"] = true;
            result["vehicle"]["id"] = carPtr->id;
            result["vehicle"]["brand"] = carPtr->brand;
            result["vehicle"]["price"] = carPtr->price;
            result["vehicle"]["fuelType"] = carPtr->fuelType;
            result["vehicle"]["mileage"] = carPtr->mileage;
        } else {
            result["found"] = false;
        }
        return crow::response(result);
    });

    // 3. POST RECOMMENDATIONS ENGINE ROUTE (Merge Sort + Priority Heap Processing)
    CROW_ROUTE(app, "/api/recommend").methods("POST"_method)([](const crow::request& req){
        auto requestBody = crow::json::load(req.body);
        if (!requestBody) return crow::response(400);

        double userBudget = requestBody["budget"].d();
        string userFuel = requestBody["fuel"].s();

        Vehicle* filteredWorkspace = nullptr;
        int count = systemInstance.getFilteredVehicles(userBudget, userFuel, filteredWorkspace);

        // Execute dynamic array Merge Sort operation
        mergeSort(filteredWorkspace, 0, count - 1);

        // Load sorted records into Max Heap Priority Queue to extract best performance values
        RecommendationPriorityQueue heapEngine;
        for(int i = 0; i < count; i++) {
            heapEngine.push(filteredWorkspace[i]);
        }

        // Package combined response parameters
        crow::json::wvalue packagedJson;
        for(int i = 0; i < count; i++) {
            packagedJson["sorted"][i]["id"] = filteredWorkspace[i].id;
            packagedJson["sorted"][i]["brand"] = filteredWorkspace[i].brand;
            packagedJson["sorted"][i]["price"] = filteredWorkspace[i].price;
            packagedJson["sorted"][i]["fuelType"] = filteredWorkspace[i].fuelType;
            packagedJson["sorted"][i]["mileage"] = filteredWorkspace[i].mileage;
        }
        
        for(int i = 0; i < heapEngine.getSize(); i++) {
            Vehicle v = heapEngine.getElement(i);
            packagedJson["heap"][i]["id"] = v.id;
            packagedJson["heap"][i]["brand"] = v.brand;
            packagedJson["heap"][i]["price"] = v.price;
            packagedJson["heap"][i]["fuelType"] = v.fuelType;
            packagedJson["heap"][i]["mileage"] = v.mileage;
        }

        delete[] filteredWorkspace;
        return crow::response(packagedJson);
    });

    // 4. ADMIN MODULE: ADD VEHICLE NODE
    CROW_ROUTE(app, "/api/admin/add").methods("POST"_method)([](const crow::request& req){
        auto body = crow::json::load(req.body);
        if (!body) return crow::response(400);

        systemInstance.addVehicle(
            body["id"].i(), 
            body["brand"].s(), 
            body["price"].d(), 
            body["fuel"].s(), 
            body["mileage"].d()
        );
        
        crow::json::wvalue res; res["success"] = true;
        return crow::response(res);
    });

    // 5. ADMIN MODULE: UNLINK NODE VIA ID
    CROW_ROUTE(app, "/api/admin/delete/<int>").methods("DELETE"_method)([](int id){
        bool success = systemInstance.deleteVehicle(id);
        crow::json::wvalue res; res["success"] = success;
        return crow::response(res);
    });

    // Serve static frontend files from the same server (no CORS issues)
    app.static_file("/", "frontend/index.html");
    app.static_file("/index.html", "frontend/index.html");
    app.static_file("/recommend.html", "frontend/recommend.html");
    app.static_file("/admin.html", "frontend/admin.html");
    app.static_file("/css/style.css", "css/style.css");
    app.static_file("/js/app.js", "js/app.js");

    // Set port listener configuration parameters
    app.port(18080).multithreaded().run();
}