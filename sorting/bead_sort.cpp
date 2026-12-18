// C++ program to implement gravity/bead sort
// Fixed version: Added negative/null pointer validation, using 64-bit size calculation, 
// replaced raw pointers with containers, and added parentheses to macros.
#include <cstdio>
#include <vector>

#define BEAD(i, j) beads[(i) * max + (j)]

// function to perform the above algorithm
// Returns false if the input is not supported by the algorithm (empty array, negative elements, or excessive memory required)
bool beadSort(int *a, int len) {
    if (a == nullptr || len <= 0)
        return false;

    // Bead sort only works for non-negative integers, negative numbers must be explicitly rejected
    for (int i = 0; i < len; i++)
        if (a[i] < 0)
            return false;

    // Find the maximum element
    int max = a[0];
    for (int i = 1; i < len; i++)
        if (a[i] > max)
            max = a[i];

    if (max == 0)
        return true;  // All elements are 0, array is already sorted

    // Use 64-bit calculation to prevent max * len overflow, and limit memory requests
    long long need = static_cast<long long>(max) * len;
    if (need > 100000000LL)
        return false;

    // RAII container, automatically releases memory on exception paths
    std::vector<unsigned char> beads(static_cast<size_t>(need), 0);

    // mark the beads
    for (int i = 0; i < len; i++)
        for (int j = 0; j < a[i]; j++) BEAD(i, j) = 1;

    for (int j = 0; j < max; j++) {
        // count how many beads are on each post
        int sum = 0;
        for (int i = 0; i < len; i++) {
            sum += BEAD(i, j);
            BEAD(i, j) = 0;
        }

        // Move beads down
        for (int i = len - sum; i < len; i++) BEAD(i, j) = 1;
    }

    // Put sorted values in array using beads
    for (int i = 0; i < len; i++) {
        int j;
        for (j = 0; j < max && BEAD(i, j); j++) {
        }

        a[i] = j;
    }
    return true;
}

// driver function to test the algorithm
int main() {
    int a[] = {5, 3, 1, 7, 4, 1, 1, 20};
    int len = sizeof(a) / sizeof(a[0]);

    if (beadSort(a, len))
        for (int i = 0; i < len; i++) printf("%d ", a[i]);
    else
        printf("Invalid input: bead sort only accepts non-negative integers");
    printf("\n");

    // Negative number test case: old code silently changed -3 to 0 and might throw bad_alloc
    int b[] = {-3, 5, 1};
    if (!beadSort(b, sizeof(b) / sizeof(b[0])))
        printf("Negative input rejected, no incorrect results produced\n");

    return 0;
}
