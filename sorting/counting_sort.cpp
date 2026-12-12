// Fixed version: Calculate value range with 64-bit, set upper limit, 
// add empty array protection, and use containers instead of raw pointers.
#include <climits>
#include <iostream>
#include <vector>

using namespace std;

// Return 0 for empty array to avoid out-of-bounds read of Arr[0]
int Max(int Arr[], int N) {
    if (N <= 0) return 0;
    int max = Arr[0];
    for (int i = 1; i < N; i++)
        if (Arr[i] > max)
            max = Arr[i];
    return max;
}

int Min(int Arr[], int N) {
    if (N <= 0) return 0;
    int min = Arr[0];
    for (int i = 1; i < N; i++)
        if (Arr[i] < min)
            min = Arr[i];
    return min;
}

void Print(const vector<int> &Arr) {
    for (int v : Arr) cout << v << ", ";
}

// Return sorted array; return empty for empty array; return empty and notify if range is too large
vector<int> Counting_Sort(int Arr[], int N) {
    if (Arr == nullptr || N <= 0) return {};

    int max = Max(Arr, N);
    int min = Min(Arr, N);

    // Key fix: Calculate range with 64-bit to avoid INT_MAX - INT_MIN + 1 overflow wrapping to 0
    long long range = static_cast<long long>(max) - min + 1;
    if (range > 100000000LL) {
        cout << "Value range too large, counting sort is not applicable" << endl;
        return {};
    }

    vector<int> Sorted_Arr(N);
    // Count array no longer uses new/delete, managed by container
    vector<int> Count(static_cast<size_t>(range), 0);

    for (int i = 0; i < N; i++) Count[Arr[i] - min]++;

    for (size_t i = 1; i < Count.size(); i++) Count[i] += Count[i - 1];

    for (int i = N - 1; i >= 0; i--) {
        Sorted_Arr[Count[Arr[i] - min] - 1] = Arr[i];
        Count[Arr[i] - min]--;
    }
    return Sorted_Arr;
}

int main() {
    int Arr[] = {47, 65, 20, 66, 25, 53, 64, 69, 72, 22,
                 74, 25, 53, 15, 42, 36, 4,  69, 86, 19};
    int N = 20;

    cout << "\n\tOriginal array = ";
    Print(vector<int>(Arr, Arr + N));

    vector<int> Sorted_Arr = Counting_Sort(Arr, N);
    cout << "\n\tSorted array = ";
    Print(Sorted_Arr);

    // Extreme case 1: Adjacent large values, small range, sorted correctly after fix
    int Near[] = {INT_MAX, INT_MAX - 5, INT_MAX - 2};
    vector<int> r1 = Counting_Sort(Near, 3);
    cout << "\n\tLarge values case = ";
    Print(r1);

    // Extreme case 2: INT_MAX and INT_MIN, range exceeds 32-bit, old code overflowed to zero-byte allocation
    int Extreme[] = {INT_MAX, INT_MIN};
    vector<int> r2 = Counting_Sort(Extreme, 2);
    cout << "\n\tFull range case = ";
    Print(r2);

    // Negative numbers case: Small range, sorted correctly after fix
    int Neg[] = {-5, -1, -9};
    vector<int> r3 = Counting_Sort(Neg, 3);
    cout << "\n\tNegative numbers case = ";
    Print(r3);
    cout << endl;

    // Empty array case: Old code reads Arr[0] out of bounds
    vector<int> e = Counting_Sort(nullptr, 0);
    cout << "\tEmpty array returned element count = " << e.size() << endl;

    return 0;
}
