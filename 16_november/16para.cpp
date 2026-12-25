
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;

    cout << "Enter the number of elements: ";
    cin >> N;

    if (N < 0) {
        cout << "Invalid number" << endl;
        return 0;
    }

    vector<int> numbers;

    for (int i = 0; i < N; i++) {
        int number;
        cout << "Enter number: ";
        cin >> number;
        numbers.push_back(number);
    }

    if (N == 0) {
        cout << "No data" << endl;
    }
    else {
        int min = numbers[0];
        int max = numbers[0];
        int sum = 0;

        for (int number : numbers) {
            if (number < min) {
                min = number;
            }

            if (number > max) {
                max = number;
            }

            sum += number;
        }

        double average = (double)sum / N;

        cout << "\nMinimum: " << min << endl;
        cout << "Maximum: " << max << endl;
        cout << "Average: " << average << endl;

        sort(numbers.begin(), numbers.end());

        cout << "\nSorted numbers: ";

        for (int number : numbers) {
            cout << number << " ";
        }

        cout << endl;

        int X;

        cout << "\nEnter X to search: ";
        cin >> X;

        if (find(numbers.begin(), numbers.end(), X) != numbers.end()) {
            cout << "Found" << endl;
        }
        else {
            cout << "Not found" << endl;
        }

       
        int count = count_if(numbers.begin(), numbers.end(),
            [average](int number) {
                return number > average;
            });

        cout << "Numbers greater than average: " << count << endl;
    }

    return 0;
}

