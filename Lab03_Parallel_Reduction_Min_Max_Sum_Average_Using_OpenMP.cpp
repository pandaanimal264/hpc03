// ==========================
// SECTION 1: HEADER FILES
// This section includes all required libraries
// ==========================

#include <iostream>     // For input and output
#include <vector>       // For dynamic array
#include <omp.h>        // For OpenMP parallel programming
#include <limits>       // For numeric limits (INT_MAX, INT_MIN)

using namespace std;


// ==========================
// SECTION 2: MAIN FUNCTION
// Implements Parallel Reduction (Min, Max, Sum, Average)
// ==========================

int main() {

    // ==========================
    // INPUT SECTION
    // ==========================

    int n;

    cout << "Enter array size: ";
    cin >> n;

    vector<int> arr(n);

    cout << "Enter elements:\n";
    for (int& x : arr) {
        cin >> x;
    }


    // ==========================
    // INITIALIZATION SECTION
    // Initialize reduction variables with identity values
    // ==========================

    int min_val = numeric_limits<int>::max();   // Identity for minimum
    int max_val = numeric_limits<int>::min();   // Identity for maximum
    long long sum = 0;                          // Identity for sum


    // ==========================
    // PARALLEL REDUCTION SECTION
    // Combines values safely using OpenMP reduction clause
    // ==========================

    /*
    Parallel Reduction Explanation:
    - Each thread computes its local min, max, and sum
    - OpenMP automatically combines results at the end
    - Avoids race conditions (as explained in theory :contentReference[oaicite:0]{index=0})
    */

    #pragma omp parallel for reduction(min:min_val) reduction(max:max_val) reduction(+:sum)
    for (int i = 0; i < n; i++) {

        // Update minimum value
        if (arr[i] < min_val)
            min_val = arr[i];

        // Update maximum value
        if (arr[i] > max_val)
            max_val = arr[i];

        // Accumulate sum
        sum += arr[i];
    }


    // ==========================
    // POST-PROCESSING SECTION
    // Calculate average from sum
    // ==========================

    double average = (double)sum / n;


    // ==========================
    // OUTPUT SECTION
    // Display results
    // ==========================

    cout << "\n--- Parallel Reduction Results ---\n";

    cout << "Minimum Value : " << min_val << endl;
    cout << "Maximum Value : " << max_val << endl;
    cout << "Sum           : " << sum << endl;
    cout << "Average       : " << average << endl;


    // ==========================
    // VISUALIZATION SECTION (STEP INSIGHT)
    // Helps understanding what operation was performed
    // ==========================

    cout << "\nComputation Insight:\n";
    cout << "- Min operation finds smallest element.\n";
    cout << "- Max operation finds largest element.\n";
    cout << "- Sum adds all elements.\n";
    cout << "- Average = Sum / Count.\n";


    // ==========================
    // CONCLUSION SECTION
    // ==========================

    cout << "\nConclusion:\n";
    cout << "Parallel Reduction efficiently avoids race conditions by using private variables per thread.\n";
    cout << "Final results are combined safely using OpenMP reduction clauses.\n";


    // Pause for user (useful in IDE)
    cout << "\nPress Enter to exit...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();

    return 0;
}