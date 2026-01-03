#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n;  // Input number of processes

    int bt[n], wt[n] = {0}, tat[n]; // Burst, Waiting, Turnaround time

    // Input burst time for each process
    for (int i = 0; i < n; i++) cin >> bt[i];

    // Calculate waiting time
    for (int i = 1; i < n; i++)
        wt[i] = wt[i - 1] + bt[i - 1];

    // Calculate turnaround time
    for (int i = 0; i < n; i++)
        tat[i] = wt[i] + bt[i];

    float twt = 0, ttat = 0;

    // Display WT and TAT, and calculate totals
    for (int i = 0; i < n; i++) {
        cout << "P" << i + 1 << ": WT=" << wt[i] << ", TAT=" << tat[i] << endl;
        twt += wt[i];
        ttat += tat[i];
    }

    // Display averages
    cout << "Avg WT=" << twt / n << ", Avg TAT=" << ttat / n << endl;
    return 0;
}