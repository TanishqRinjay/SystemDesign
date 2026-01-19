
#include <iostream>
#include<bits/stdc++.h>
using namespace std;

class Vehicle{
    public:
        virtual void createVehicle() = 0;
};
class Car: public Vehicle{
    public:
        void createVehicle();
};

class Bike: public Vehicle{
    public:
        void createVehicle();
};
void Car::createVehicle(){
    cout<<"Created car";
}
void Bike::createVehicle(){
    cout<<"Created Bike";
}

// int main()
// {
//     string vehicleType;
//     cin>>vehicleType;
//     Vehicle * vehicle;
//     if(vehicleType == "car"){
//         vehicle = new Car();
//     }
//     else if (vehicleType == "bike"){
//         vehicle = new Bike();
//     }
//     vehicle->createVehicle();
//     return 0;
// }


// FACTORY PATTERN STARTS FROM HERE, IN ABOVE CODE CLIENT WILL HAVE TO CHANGE HIS CODE WHEN NEW VEHICLE TYPE IS ADDED
// WE WILL USE FACTORY PATTERN TO SOLVE THIS PROBLEM

class VehicleFactory{
    public:
        static Vehicle* getVehicle(string vehicleType);
};

Vehicle * VehicleFactory::getVehicle(string vehicleType){
    Vehicle * vehicle;
    if(vehicleType == "car"){
        vehicle = new Car();
    }
    else if(vehicleType == "bike"){
        vehicle = new Bike();
    }
    return vehicle;
}

int main(){
    string vehicleType;
    cin>>vehicleType;
    Vehicle * vehicle = VehicleFactory::getVehicle(vehicleType);
    vehicle->createVehicle();
    return 0;
}