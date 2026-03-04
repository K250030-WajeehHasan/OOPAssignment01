#include <iostream>
#include <vector>
#include <memory>
#include <algorithm>

using namespace std;

class Engine {
private:
    int horsepower;
    string fuelType;
    double capacity;
    const string serialNumber;

public:
    Engine(int hp = 0, string fuel = "Petrol",
           double cap = 0.0, string serial = "ENG-000")
        : horsepower(hp), fuelType(fuel),
          capacity(cap), serialNumber(serial) {}

    void display() const {
        cout << "Engine Serial: " << serialNumber
             << " | HP: " << horsepower
             << " | Fuel: " << fuelType
             << " | Capacity: " << capacity << "L\n";
    }
};

class Car {
private:
    const int carID;
    string brand;
    string model;
    int year;
    double price;
    double mileage;
    bool verified;
    Engine engine;

    static int totalCars;

public:
    Car(int id, string b, string m, int y,double p, double km, Engine e)
        : carID(id), brand(b), model(m),
          year(y), price(p), mileage(km),
          verified(false), engine(e) {
        totalCars++;
    }

    int getID() const { return carID; }
    double getPrice() const { return price; }
    string getBrand() const { return brand; }
    string getModel() const { return model; }

    bool isVerified() const { return verified; }
    void approve() { verified = true; }

    bool matches(string b, string m, double maxPrice) const {
        return verified && brand == b &&
               model == m && price <= maxPrice;
    }

    void display() const {
        if (!verified) return;

        cout << "\nCar ID: " << carID
             << "\nBrand: " << brand
             << "\nModel: " << model
             << "\nYear: " << year
             << "\nPrice: " << price
             << "\nMileage: " << mileage << " km\n";
        engine.display();
        cout << "-----------------------------\n";
    }

    static int getTotalCars() { return totalCars; }
};

int Car::totalCars = 0;

class Person {
protected:
    int id;
    string name;
    string contact;

public:
    Person(int i, string n, string c)
        : id(i), name(n), contact(c) {}

    virtual void displayProfile() const {
        cout << "\nID: " << id
             << "\nName: " << name
             << "\nContact: " << contact << endl;
    }

    virtual ~Person() {}
};

class Wishlist {
private:
    vector<shared_ptr<Car>> cars;

public:
    void addCar(shared_ptr<Car> car) {
        if (car && car->isVerified()) {
            cars.push_back(car);
            cout << "Car added to wishlist.\n";
        }
    }

    void show() const {
        cout << "\n--- Wishlist ---\n";
        for (auto &car : cars)
            car->display();
    }
};

class Customer : public Person {
private:
    Wishlist wishlist;

public:
    Customer(int i, string n, string c)
        : Person(i, n, c) {}

    void addToWishlist(shared_ptr<Car> car) {
        wishlist.addCar(car);
    }

    void viewWishlist() const {
        wishlist.show();
    }
};

class Admin : public Person {
public:
    Admin(int i, string n, string c)
        : Person(i, n, c) {}

    void approveCar(shared_ptr<Car> car) {
        if (car) {
            car->approve();
            cout << "Car approved successfully.\n";
        }
    }
};

class Inventory {
private:
    vector<shared_ptr<Car>> cars;

public:
    void addCar(shared_ptr<Car> car) {
        cars.push_back(car);
        cout << "Car added to inventory.\n";
    }

    void removeCar(int id) {
        cars.erase(remove_if(cars.begin(), cars.end(),
            [id](shared_ptr<Car> c) {
                return c->getID() == id;
            }), cars.end());
        cout << "Car removed (if existed).\n";
    }

    shared_ptr<Car> findCar(int id) {
        for (auto &car : cars)
            if (car->getID() == id)
                return car;
        return nullptr;
    }

    void search(string b, string m, double budget) const {
        cout << "\nSearch Results:\n";
        for (auto &car : cars)
            if (car->matches(b, m, budget))
                car->display();
    }

    void showAll() const {
        cout << "\n--- Verified Cars ---\n";
        for (auto &car : cars)
            car->display();
    }
};

class Validator {
public:
    static bool validPrice(double price) {
        return price > 0;
    }

    static bool validYear(int year) {
        return year >= 1990 && year <= 2026;
    }
};

class Menu {
public:
    static void show() {
        cout << "\n====== CAR MARKETPLACE ======\n"
             << "1. Add Car\n"
             << "2. Remove Car\n"
             << "3. Approve Car\n"
             << "4. Search Car\n"
             << "5. Add to Wishlist\n"
             << "6. View Wishlist\n"
             << "7. Show All Cars\n"
             << "0. Exit\n"
             << "Choose option: ";
    }
};

class MarketplaceSystem {
private:
    Inventory inventory;
    Admin admin;
    Customer customer;

public:
    MarketplaceSystem()
        : admin(1, "System Admin", "admin@cars.com"),
          customer(2, "Ahmed", "ahmed@mail.com") {}

    void run() {
        int option = -1;

        while (option != 0) {
            Menu::show();
            cin >> option;

            switch (option) {
            case 1: {
                int id, year;
                string brand, model;
                double price, mileage;

                cout << "ID: "; cin >> id;
                cout << "Brand: "; cin >> brand;
                cout << "Model: "; cin >> model;
                cout << "Year: "; cin >> year;
                cout << "Price: "; cin >> price;
                cout << "Mileage: "; cin >> mileage;

                if (!Validator::validPrice(price) ||
                    !Validator::validYear(year)) {
                    cout << "Invalid car data.\n";
                    break;
                }

                Engine engine(150, "Petrol", 1.8, "ENG-101");

                shared_ptr<Car> car =
                    make_shared<Car>(id, brand, model,
                                     year, price, mileage, engine);

                inventory.addCar(car);
                break;
            }
            case 2: {
                int id;
                cout << "Enter ID: ";
                cin >> id;
                inventory.removeCar(id);
                break;
            }
            case 3: {
                int id;
                cout << "Enter ID to approve: ";
                cin >> id;
                admin.approveCar(inventory.findCar(id));
                break;
            }
            case 4: {
                string b, m;
                double budget;
                cout << "Brand: "; cin >> b;
                cout << "Model: "; cin >> m;
                cout << "Budget: "; cin >> budget;
                inventory.search(b, m, budget);
                break;
            }
            case 5: {
                int id;
                cout << "Enter Car ID: ";
                cin >> id;
                customer.addToWishlist(inventory.findCar(id));
                break;
            }
            case 6:
                customer.viewWishlist();
                break;
            case 7:
                inventory.showAll();
                break;
            case 0:
                cout << "Exiting system...\n";
                break;
            default:
                cout << "Invalid option.\n";
            }
        }

        cout << "\nTotal Cars Created: "
             << Car::getTotalCars() << endl;
    }
};

int main() {
    MarketplaceSystem system;
    system.run();
    return 0;
}
