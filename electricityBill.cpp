#include <iostream>
#include <vector>
using namespace std;

#define BASE_RATE 8.0

struct Appliance {
    string name;
    double watts;
    double hrPerDay;
    int startHr, endHr;
};

bool isPeak(int start, int end) {
    return (start >= 6 && end <= 10) || (start >= 18 && end <= 22);
}

int main() {
    int n;
    cout << "Welcome to the Energy Saving Helper" << endl;
    cout << "Enter the number of appliances: ";
    cin >> n;

    vector<Appliance> all;
    cin.ignore(); 
    for (int i = 0; i < n; ++i) {
        Appliance a;
        cout << "\nAppliance " << i + 1 << " name: ";
        getline(cin, a.name);
        cout << "Power (in Watts): ";
        cin >> a.watts;
        cout << "Usage per day (in hrs): ";
        cin >> a.hrPerDay;
        cout << "Time used (start hr 0–23): ";
        cin >> a.startHr;
        cout << "End hr: ";
        cin >> a.endHr;
        cin.ignore(); 
        all.push_back(a);
    }

    double total = 0, saveAmount = 0;

    cout << "\nUsage Summary:\n";

    for (auto& a : all) {
        double extraRate = isPeak(a.startHr, a.endHr) ? 1.5 : 1.0;
        double cost = (a.watts * a.hrPerDay / 1000.0) * BASE_RATE * 30 * extraRate;
        total += cost;

        cout << a.name << " → ₹" << (int)(cost + 0.5) << " per month" << endl;

        if (extraRate > 1.0) {
            cout << "  Try using it during low-demand hrs to reduce cost." << endl;
            saveAmount += cost * 0.25;
        }

        if (a.name == "Geyser" || a.name == "geyser") {
            cout << "  Tip: A solar water heater can reduce your bill." << endl;
            saveAmount += 500;
        }

        if (a.name == "AC" || a.name == "ac") {
            cout << "  Tip: An inverter model can use less electricity." << endl;
            saveAmount += 300;
        }
    }

    cout << "\nEstimated Total Monthly Bill: ₹" << (int)(total + 0.5) << endl;
    cout << "Possible Monthly Savings: ₹" << (int)(saveAmount + 0.5) << endl;

    return 0;
}
