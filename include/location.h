#ifndef LOCATION_H
#define LOCATION_H

#include <string>

class Location
{
private:
    int locationId;
    std::string addressLine1;
    std::string addressLine2;
    std::string city;
    std::string state;
    std::string postalCode;
    std::string country;
    int zoneId;

public:
    // Constructors
    Location();
    Location(const std::string &addressLine1, const std::string &city,
             const std::string &state, const std::string &postalCode,
             const std::string &country = "India");

    // Getters
    int getLocationId() const { return locationId; }
    std::string getAddressLine1() const { return addressLine1; }
    std::string getAddressLine2() const { return addressLine2; }
    std::string getCity() const { return city; }
    std::string getState() const { return state; }
    std::string getPostalCode() const { return postalCode; }
    std::string getCountry() const { return country; }
    int getZoneId() const { return zoneId; }

    // Setters
    void setAddressLine1(const std::string &addressLine1);
    void setAddressLine2(const std::string &addressLine2);
    void setCity(const std::string &city);
    void setState(const std::string &state);
    void setPostalCode(const std::string &postalCode);
    void setCountry(const std::string &country);
    void setZoneId(int zoneId);

    // Database operations
    bool save();
    bool update();
    bool remove();
    static Location *findById(int id);
    static std::vector<Location> findByZone(int zoneId);

    // Utility methods
    std::string getFullAddress() const;
};

#endif // LOCATION_H
