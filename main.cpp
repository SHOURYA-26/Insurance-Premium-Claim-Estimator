
#include <iostream>
#include <string>
using namespace std;

class Policy {
protected:
    int age;
    const double cover;
    const double deductible;

public:
    Policy(int a, double c, double d)
        : age(a), cover(c), deductible(d) {}

    virtual double premium() = 0;
    virtual double claimAmount(double claim) = 0;

    virtual string getName() = 0;

    virtual ~Policy() {}
};

class HealthPolicy : public Policy {
public:
    HealthPolicy(int a, double c, double d)
        : Policy(a, c, d) {
        if (a < 18 || a > 65)
            throw string("Invalid health insurance age!");
    }

    double premium() override {
        return cover * 0.05;
    }

    double claimAmount(double claim) override {
        if (claim > cover)
            throw string("Claim exceeds health cover!");

        return (claim > deductible) ? claim - deductible : 0;
    }

    string getName() override {
        return "Health Insurance";
    }
};

class VehiclePolicy : public Policy {
    int vehicleAge;
    int engineCC;

public:
    VehiclePolicy(int a, double c, double d, int v, int e)
        : Policy(a, c, d), vehicleAge(v), engineCC(e) {
        if (v < 0 || v > 20)
            throw string("Invalid vehicle age!");
    }

    double premium() override {
        return 2000 + (vehicleAge * 500) + (engineCC * 2);
    }

    double claimAmount(double claim) override {
        if (claim > cover)
            throw string("Claim exceeds vehicle cover!");

        return (claim > deductible) ? claim - deductible : 0;
    }

    string getName() override {
        return "Vehicle Insurance";
    }
};

class LifePolicy : public Policy {
public:
    LifePolicy(int a, double c, double d)
        : Policy(a, c, d) {
        if (a < 18 || a > 60)
            throw string("Invalid life insurance age!");
    }

    double premium() override {
        return (cover * 0.02) + (age * 100);
    }

    double claimAmount(double claim) override {
        if (claim > cover)
            throw string("Claim exceeds life cover!");

        return (claim > deductible) ? claim - deductible : 0;
    }

    string getName() override {
        return "Life Insurance";
    }
};

class Portfolio {
    Policy* policies[3];
    int count;

public:
    Portfolio() {
        count = 0;
    }

    void addPolicy(Policy* p) {
        if (count < 3)
            policies[count++] = p;
    }

    void display() {
        cout << "\n===== INSURANCE PORTFOLIO =====\n";

        for (int i = 0; i < count; i++) {
            try {
                double claim;
                cout << "\n" << policies[i]->getName() << endl;

                cout << "Enter claim amount: ";
                cin >> claim;

                cout << "Premium: Rs. "
                     << policies[i]->premium() << endl;

                cout << "Approved Claim: Rs. "
                     << policies[i]->claimAmount(claim) << endl;
            }
            catch (string error) {
                cout << "Error: " << error << endl;
            }
        }
    }
};

int main() {
    try {
        HealthPolicy health(30, 500000, 5000);
        VehiclePolicy vehicle(35, 300000, 2000, 5, 1200);
        LifePolicy life(25, 1000000, 10000);

        Portfolio p;

        p.addPolicy(&health);
        p.addPolicy(&vehicle);
        p.addPolicy(&life);

        p.display();
    }
    catch (string error) {
        cout << "Policy Error: " << error << endl;
    }

    return 0;
}
