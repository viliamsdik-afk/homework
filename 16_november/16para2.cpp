#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    vector<int> numbers = {10, 4, 8, 2, 6};
    double average = 6;

    sort(numbers.begin(), numbers.end());

    cout << "Sorted numbers: ";

    for (int number : numbers) {
        cout << number << " ";
    }

    cout << endl;

    int X;

    cout << "Enter X: ";
    cin >> X;

    if (find(numbers.begin(), numbers.end(), X) != numbers.end()) {
        cout << "Found" << endl;
    }
    else {
        cout << "Not found" << endl;
    }

    int result = count_if(numbers.begin(), numbers.end(),
        [average](int number) {
            return number > average;
        });

    cout << "Numbers greater than average: " << result << endl;

    return 0;
}

