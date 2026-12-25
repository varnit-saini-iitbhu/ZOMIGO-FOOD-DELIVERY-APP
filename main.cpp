#include <iostream>
#include "ZomigoApp.h"
using namespace std;

int main() {
    // Create ZomigoApp Object
    ZomigoApp* zomigo = new ZomigoApp();

    // Simulate a user coming in (Happy Flow)
    User* user = new User(101, "Aditya", "Delhi");
    cout << "User: " << user->getName() << " is active." << endl;

    // User searches for restaurants by location
    vector<Restaurant*> restaurantList = zomigo->searchRestaurants("Delhi");

    if (restaurantList.empty()) {
        cout << "No restaurants found!" << endl;
        return 0;
    }
    cout << "Found Restaurants:" << endl;
    for (auto restaurant : restaurantList) {
        cout << " - " << restaurant->getName() << endl;
    }

    // User selects a restaurant
    zomigo->selectRestaurant(user, restaurantList[0]);

    cout << "Selected restaurant: " << restaurantList[0]->getName() << endl;

    // User adds items to the cart
    zomigo->addToCart(user, "P1");
    zomigo->addToCart(user, "P2");

    zomigo->printUserCart(user);

    // User checkout the cart
    Order* order = zomigo->checkoutNow(user, "Delivery", new UpiPaymentStrategy("1234567890"));
    
    // User pay for the cart. If payment is success, notification is sent.
    zomigo->payForOrder(user, order);

    // Cleanup Code.
    delete zomigo;
    delete user;
    
    return 0;
}