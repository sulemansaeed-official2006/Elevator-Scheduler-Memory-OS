#include <iostream>
using namespace std;

int main() {
    int m, p;

    cout << "Enter number of memory blocks: ";
    cin >> m;

    int block[m], originalBlock[m], used[m];
    for (int i = 0; i < m; i++) {
        cout << "Enter size of block " << i + 1 << ": ";
        cin >> block[i];
        originalBlock[i] = block[i];
        used[i] = 0;
    }

    cout << "\nEnter number of processes: ";
    cin >> p;

    int process[p];
    for (int i = 0; i < p; i++) {
        cout << "Enter size of process " << i + 1 << ": ";
        cin >> process[i];
    }

    int allocation[p];
    for (int i = 0; i < p; i++)
        allocation[i] = -1;

    // ---------- LAST FIT ALLOCATION ----------
    for (int i = 0; i < p; i++) {
        for (int j = m - 1; j >= 0; j--) {
            if (block[j] >= process[i]) {
                allocation[i] = j;
                block[j] -= process[i];
                used[j] += process[i];
                break;
            }
        }
    }

    // ---------- OUTPUT TABLE ----------
    cout << "\nPROCESS / MEMORY BLOCKS\n\n";

    // Header
    cout << "Process(Size)  ";
    for (int i = 0; i < m; i++) {
        cout << originalBlock[i] << "   ";
    }
    cout << endl;

    cout << "----------------------------------------------\n";

    // Rows
    for (int i = 0; i < p; i++) {
        cout << "P" << i + 1 << "(" << process[i] << ")";

        // spacing after process column
        if (process[i] < 100)
            cout << "         ";
        else
            cout << "        ";

        for (int j = 0; j < m; j++) {
            if (allocation[i] == j)
                cout << "?     ";
            else
                cout << "-     ";
        }
        cout << endl;
    }

    // ---------- MEMORY USAGE ----------
    cout << "\nMEMORY USAGE PER BLOCK\n";
    for (int i = 0; i < m; i++) {
        cout << "Block " << originalBlock[i]
             << " -> Used: " << used[i]
             << ", Free: " << block[i] << endl;
    }

    // ---------- UNALLOCATED PROCESSES ----------
    cout << "\nUNALLOCATED PROCESSES\n";
    bool found = false;
    for (int i = 0; i < p; i++) {
        if (allocation[i] == -1) {
            cout << "Process P" << i + 1
                 << " (Size " << process[i] << ")\n";
            found = true;
        }
    }
    if (!found)
        cout << "All processes allocated successfully.\n";

    return 0;
}

