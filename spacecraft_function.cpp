
#include <iostream>
using namespace std;

enum class SpacecraftMode {
    BOOT,
    STANDBY,
    NOMINAL,
    SAFE
};

class Spacecraft {

private:
    SpacecraftMode currentMode;

    bool batteryHealthy;
    bool temperatureHealthy;
    bool sensorsHealthy;
public:

    // Constructor: initialize spacecraft
    Spacecraft() {
        currentMode = SpacecraftMode::BOOT;

        batteryHealthy = true;
        temperatureHealthy = true;
        sensorsHealthy = true;
    }

    // Check whether all critical systems are healthy
    bool systemsHealthy() {
        return batteryHealthy &&
               temperatureHealthy &&
               sensorsHealthy;
    }

    // Request a state transition
    void transitionTo(SpacecraftMode requestedMode) {

        bool allowed = false;

        if (currentMode == SpacecraftMode::BOOT &&
            requestedMode == SpacecraftMode::STANDBY) {
            allowed = true;
        }

        else if (currentMode == SpacecraftMode::STANDBY &&
                 requestedMode == SpacecraftMode::NOMINAL &&
                 systemsHealthy()) {
            allowed = true;
        }

        else if (currentMode == SpacecraftMode::NOMINAL &&
                 requestedMode == SpacecraftMode::SAFE) {
            allowed = true;
        }

        else if (currentMode == SpacecraftMode::SAFE &&
                 requestedMode == SpacecraftMode::STANDBY &&
                 systemsHealthy()) {
            allowed = true;
        }

        if (allowed) {
            currentMode = requestedMode;
            cout << "Transition accepted" << endl;
        }
        else {
            cout << "Transition rejected" << endl;
        }
    }

    // Simulate a battery fault
    void simulateBatteryFault() {

        batteryHealthy = false;

        cout << "WARNING: Low battery detected" << endl;

        if (currentMode == SpacecraftMode::NOMINAL) {
            transitionTo(SpacecraftMode::SAFE);
        }
    }

    // Simulate recovery
    void restoreBattery() {
        batteryHealthy = true;
        cout << "Battery condition restored" << endl;
    }
    void simulateTemperatureFault() {

        temperatureHealthy = false;

        cout << "WARNING: High temperature detected" << endl;

        if (currentMode == SpacecraftMode::NOMINAL) {
            transitionTo(SpacecraftMode::SAFE);
        }
    }
    void restoreTemperature() {
        temperatureHealthy = true;
        cout << "Temperature condition restored" << endl;
    }

};

int main() {

    Spacecraft spacecraft;

    spacecraft.transitionTo(SpacecraftMode::STANDBY);

    spacecraft.transitionTo(SpacecraftMode::NOMINAL);

    spacecraft.simulateBatteryFault();

    // Attempt recovery before restoring battery
    spacecraft.transitionTo(SpacecraftMode::STANDBY);

    // Restore battery and attempt recovery
    spacecraft.restoreBattery();

    spacecraft.transitionTo(SpacecraftMode::STANDBY);

    spacecraft.simulateTemperatureFault();

    spacecraft.restoreTemperature();

    spacecraft.transitionTo(SpacecraftMode::STANDBY);

    return 0;
}
