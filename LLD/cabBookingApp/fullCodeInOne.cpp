#include<bits/stdc++.h>
#include<mutex>
using namespace std;

static int nextTripId = 1;

enum class RATING {
	UNASSIGNED,
	ONE_STAR,
	TWO_STAR,
	THREE_STAR,
	FOUR_STAR,
	FIVE_STAR,
};

enum class TRIP_STATUS {
	UNASSIGNED,
	DRIVER_ON_THE_WAY,
	DRIVER_ARRIVED,
	STARTED,
	PAUSED,
	CANCELLED,
	ENDED,
};


class Location{
    float lat;
    float longi;
    public:
        Location(float pLat, float pLong){
            lat = pLat;
            longi = pLong;
        }
        float getLocationLong(){
            return longi;
        }
        float getLocationLat(){
            return lat;
        }
};

class Rider{
    string name;
    RATING rating;
    public:
        Rider(string pName, RATING pRating){
            name = pName;
            rating = pRating;
        }
        string getRiderName(){
            return name;
        }
        RATING getRating(){
            return rating;
        }
};

class Driver{
    string name;
    bool avail;
    RATING rating;
    public:
        Driver(string pName, RATING pRating){
            name = pName;
            rating = pRating;
        }
        void updateAvail(bool pAvail){
            avail = pAvail;
        }
        string getDriverName(){
            return name;
        }
        RATING getRating(){
            return rating;
        }
};


class Util{
    public:
        static string ratingToString(RATING pRating){
            switch(pRating){
                case RATING::ONE_STAR:
                    return "one star";
                case RATING::TWO_STAR:
                    return "two star";
                case RATING::THREE_STAR:
                    return "three star";
                case RATING::FOUR_STAR:
                    return "four star";
                case RATING::FIVE_STAR:
                    return "five_star";
            }
        }
        static bool isHighRating(RATING pRating){
            return pRating == RATING::FOUR_STAR || pRating == RATING::FIVE_STAR;
        }
};


class TripMetaData{
    RATING riderRating;
    RATING driverRating;
    Location* srcLoc;
    Location* dstLoc;
    public:
        TripMetaData(Location* pSrcLoc, Location* pDstLoc, RATING pRiderRating){
            srcLoc = pSrcLoc;
            dstLoc = pDstLoc;
            riderRating = pRiderRating;
            driverRating = RATING::UNASSIGNED;
        }
        RATING getRiderRating(){
            return riderRating;
        }
        RATING getDriverRating(){
            return driverRating;
        }
        void setDriverRating(RATING pDriverRating){
            driverRating = pDriverRating;
        }
        void setRiderRating(RATING pRiderRating){
            riderRating = pRiderRating;
        }
};


class PricingStrategy{
    public:
        virtual double calculatePrice(TripMetaData* pTripMetaData) = 0;
};

class DriverMatchingStrategy{
    public:
        virtual Driver* matchDriver(TripMetaData* pTripMetadata) = 0;
};


class Trip{
    Rider* rider;
    Driver* driver;
    Location* srcLoc;
    Location* dstLoc;
    TRIP_STATUS status;
    int tripId;
    double price;
    PricingStrategy* pricingStrategy;
    DriverMatchingStrategy* driverMatchingStrategy;
    public:
        Trip(Rider* pRider, Driver* pDriver, Location* pSrcLoc, Location* pDstLoc, double pPrice,
            PricingStrategy* pPricingStrategy, DriverMatchingStrategy* pDriverMatchingStrategy){
                rider = pRider;
                driver = pDriver;
                srcLoc = pSrcLoc;
                dstLoc = pDstLoc;
                price = pPrice;
                pricingStrategy = pPricingStrategy;
                driverMatchingStrategy = pDriverMatchingStrategy;
                status = TRIP_STATUS::DRIVER_ON_THE_WAY;
                tripId = nextTripId;
                nextTripId++;
        }
        int getTripId(){
            return tripId;
        }
        void displayTripDetails(){
            cout<<endl;
            cout<<"Trip id - "<< tripId<<endl;
            cout<<"Rider - "<< rider->getRiderName()<<endl;
            cout<<"Driver - "<< driver->getDriverName()<<endl;
            cout<<"Price - "<< price<<endl;
            cout<<"Locations - "<< srcLoc->getLocationLat()<<", "<<srcLoc->getLocationLong()<<" and "<<dstLoc->getLocationLat()<<", "<<dstLoc->getLocationLong()<<endl;
            
        }
};


class RiderMgr{
    RiderMgr(){}
    static RiderMgr* riderMgrInstance;
    static mutex mtx;
    unordered_map<string, Rider*> ridersMap;
    public:
        static RiderMgr* getRiderMgr();
        void addRider(string pRiderName, Rider* pRider);
        Rider* getRider(string pRiderName);
};

RiderMgr* RiderMgr::riderMgrInstance = nullptr;
mutex RiderMgr::mtx;


class DriverMgr{
    DriverMgr(){}
    static DriverMgr* driverMgrInstance;
    static mutex mtx;
    unordered_map<string, Driver*> driversMap;
    public:
        static DriverMgr* getDriverMgr();
        void addDriver(string pDriverName, Driver* pDriver);
        Driver* getDriver(string pDriverName);
        unordered_map<string, Driver*> getDriversMap();
};

DriverMgr* DriverMgr::driverMgrInstance = nullptr;
mutex DriverMgr::mtx;


class TripMgr{
    TripMgr(){
        riderMgr = RiderMgr::getRiderMgr();
        driverMgr = DriverMgr::getDriverMgr();
    }
    RiderMgr* riderMgr;
    DriverMgr* driverMgr;
    static TripMgr* tripMgrInstance;
    static mutex mtx;
    unordered_map<int, TripMetaData*> tripsMetaDataInfo;
    unordered_map<int, Trip*> tripsInfo;
    public:
        static TripMgr* getTripMgr();
        void createTrip(Rider* pRider, Location* pSrcLoc, Location* pDstLoc);
        unordered_map<int, Trip*> getTripsMap();
};

TripMgr* TripMgr::tripMgrInstance = nullptr;
mutex TripMgr::mtx;

class StrategyMgr{
    static StrategyMgr* strategyMgrInstance;
    static mutex mtx;
    StrategyMgr(){}
    public:
        static StrategyMgr* getStrategyMgr();
        PricingStrategy* determinePricingStrategy(TripMetaData* metaData);
        DriverMatchingStrategy* determineMatchingStrategy(TripMetaData* metaData);
};

StrategyMgr* StrategyMgr::strategyMgrInstance = nullptr;
mutex StrategyMgr::mtx;


RiderMgr* RiderMgr::getRiderMgr(){
    if(riderMgrInstance == nullptr){
        mtx.lock();
        if(riderMgrInstance == nullptr){
            riderMgrInstance = new RiderMgr();
        }
        mtx.unlock();
    }
    return riderMgrInstance;
}

void RiderMgr::addRider(string pRiderName, Rider* rider){
    ridersMap[pRiderName] = rider;
}

DriverMgr* DriverMgr::getDriverMgr(){
    if(driverMgrInstance == nullptr){
        mtx.lock();
        if(driverMgrInstance == nullptr){
            driverMgrInstance = new DriverMgr();
        }
        mtx.unlock();
    }
    return driverMgrInstance;
}

void DriverMgr::addDriver(string pDriverName, Driver* driver){
    driversMap[pDriverName] = driver;
}

unordered_map<string, Driver*> DriverMgr::getDriversMap(){
    return driversMap;
}


StrategyMgr* StrategyMgr::getStrategyMgr(){
    if(strategyMgrInstance == nullptr){
        mtx.lock();
        if(strategyMgrInstance == nullptr){
            strategyMgrInstance = new StrategyMgr();
        }
        mtx.unlock();
    }
    return strategyMgrInstance;
}

TripMgr* TripMgr::getTripMgr(){
    if(tripMgrInstance == nullptr){
        mtx.lock();
        if(tripMgrInstance == nullptr){
            tripMgrInstance = new TripMgr();
        }
        mtx.unlock();
    }
    return tripMgrInstance;
}

class RatingBasedPricingStrategy : public PricingStrategy{
    public:
        double calculatePrice(TripMetaData* pTripMetadata){
            double price = Util::isHighRating(pTripMetadata->getRiderRating())? 55.0 : 65.0;
            cout<<"Based on "<<Util::ratingToString(pTripMetadata->getRiderRating())<<" rider rating, price of the trip is "<<price<<endl;
            return price;
        }
};

class DefaultPricingStrategy : public PricingStrategy{
    public:
        double calculatePrice(TripMetaData* pTripMetadata){
            cout<<"Based on default strategy, price is 100"<<endl;
            return 100.0;
        }
};

class LeastTimeBasedMatchingStrategy : public DriverMatchingStrategy{
    public:
        Driver* matchDriver(TripMetaData* pMetaData){
            DriverMgr* driverMgr = DriverMgr::getDriverMgr();
            if((driverMgr->getDriversMap()).size() == 0){
                cout<<"No drivers found"<<endl;
            }
            cout<<"Using quadtree to see the nearest cabs, using driver manager to get details of driver"<<endl;
            Driver* driver = ((driverMgr->getDriversMap()).begin())->second;
            cout<<"Setting driver to "<<driver->getDriverName()<<" as driver name"<<endl;
            pMetaData->setDriverRating(driver->getRating());
            return driver;
        }
};

DriverMatchingStrategy* StrategyMgr::determineMatchingStrategy(TripMetaData* metaData) {
	cout << "Based on location and other factors, setting matching strategy" << endl;
	return new LeastTimeBasedMatchingStrategy();
}

PricingStrategy* StrategyMgr::determinePricingStrategy(TripMetaData* metaData){
    cout<<"Based on location and ratings, setting pricing strategy"<<endl;
    return new DefaultPricingStrategy();
}

void TripMgr::createTrip(Rider* pRider, Location* pSrcLoc, Location* pDstLoc){
    TripMetaData* metaData = new TripMetaData(pSrcLoc, pDstLoc, pRider->getRating());
    StrategyMgr* strategyMgr = StrategyMgr::getStrategyMgr();
    PricingStrategy* pricingStrategy = strategyMgr->determinePricingStrategy(metaData);
    DriverMatchingStrategy* driverMatchingStrategy = strategyMgr->determineMatchingStrategy(metaData);
    
    Driver* driver = driverMatchingStrategy->matchDriver(metaData);
    double tripPrice = pricingStrategy->calculatePrice(metaData);
    
    Trip* trip = new Trip(pRider, driver, pSrcLoc, pDstLoc, tripPrice, pricingStrategy, driverMatchingStrategy);
    int tripId = trip->getTripId();
    tripsInfo[tripId] = trip;
    tripsMetaDataInfo[tripId] = metaData;
}

unordered_map<int, Trip*> TripMgr::getTripsMap(){
    return tripsInfo;
}

int main(){
    Rider* tanishqRider = new Rider("Tanishq", RATING::TWO_STAR);
    Rider* sanchitRider = new Rider("Sanchit", RATING::FIVE_STAR);
    RiderMgr* riderMgr = RiderMgr::getRiderMgr();
    riderMgr->addRider("tanishq", tanishqRider);
    riderMgr->addRider("sanchit", sanchitRider);


    Driver* yogitaDriver = new Driver("Yogita", RATING::THREE_STAR);
    Driver* riddhiDriver = new Driver("Riddhi", RATING::FOUR_STAR);
    DriverMgr* driverMgr = DriverMgr::getDriverMgr();
    driverMgr->addDriver("yogita", yogitaDriver);
    driverMgr->addDriver("riddhi", riddhiDriver);

    TripMgr* tripMgr = TripMgr::getTripMgr();
    cout<<endl<<"Creating trip for tanishq from location (10, 0) to (20, 0)"<<endl;
    tripMgr->createTrip(tanishqRider, new Location(10, 0), new Location(20, 0));
    
    cout<<endl<<"Creating trip for sanchit from location (10, 10) to (20, 10)"<<endl;
    tripMgr->createTrip(sanchitRider, new Location(10, 10), new Location(20, 10));

    unordered_map<int, Trip*> tripsMap = tripMgr->getTripsMap();
    for(auto mapVal: tripsMap){
        (mapVal.second)->displayTripDetails();
    }
    return 0;
}

