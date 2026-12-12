// Section 9
// Shipping

/*
    Shipping cost calculator

    Ask the user for package dimensions in inches:
    length, width, height - these should be integers.

    All dimensions must be positive and 10 inches or less, or we cannot ship it.

    Base cost: $2.50
    For volume above 100 and up to 500 cubic inches, there is a 10% surcharge.
    For volume above 500 cubic inches, there is a 25% surcharge instead.
*/

#include <iostream>
#include <iomanip>
#include <limits>

using namespace std;

int main() {
    int length{}, width{}, height{};
    double base_cost{2.50};

    const int tier1_threshold{100};      // volume
    const int tier2_threshold{500};      // volume
    const int max_dimension_length{10};  // inches

    double tier1_surcharge{0.10};  // 10% extra
    double tier2_surcharge{0.25};  // 25% extra
    int package_volume{};

    cout << "Welcome to the package cost calculator" << endl;
    cout << "Enter length, width, and height of the package separated by spaces: ";
    if (!(cin >> length >> width >> height)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input - please enter integers only" << endl;
        return 1;
    }

    if (length <= 0 || width <= 0 || height <= 0) {
        cout << "Sorry, package rejected - dimensions must be positive" << endl;
    } else if (length > max_dimension_length ||
               width > max_dimension_length ||
               height > max_dimension_length) {
        cout << "Sorry, package rejected - dimensions exceed the limit" << endl;
    } else {
        double package_cost{};
        package_volume = length * width * height;
        package_cost = base_cost;

        if (package_volume > tier2_threshold) {
            package_cost += package_cost * tier2_surcharge;
            cout << "Adding tier 2 surcharge" << endl;
        } else if (package_volume > tier1_threshold) {
            package_cost += package_cost * tier1_surcharge;
            cout << "Adding tier 1 surcharge" << endl;
        }

        cout << fixed << setprecision(2);
        cout << "The volume of your package is: " << package_volume << endl;
        cout << "Your package will cost $" << package_cost << " to ship" << endl;
    }

    cout << endl;
    return 0;
}
