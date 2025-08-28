#include <bits/stdc++.h>
#include "json.hpp"
using namespace std;
using json = nlohmann::json;

// Function to convert string in base `b` to long long
long long decodeBase(const string &val, int base) {
    long long result = 0;
    for (char c : val) {
        int digit;
        if (c >= '0' && c <= '9') digit = c - '0';
        else if (c >= 'a' && c <= 'z') digit = 10 + (c - 'a');
        else if (c >= 'A' && c <= 'Z') digit = 10 + (c - 'A');
        else digit = 0;
        result = result * base + digit;
    }
    return result;
}

// Gaussian elimination solver
vector<long double> solveLinear(vector<vector<long double>> A, vector<long double> B) {
    int n = A.size();
    for (int i = 0; i < n; i++) {
        // Partial pivoting
        int pivot = i;
        for (int r = i+1; r < n; r++) {
            if (fabsl(A[r][i]) > fabsl(A[pivot][i]))
                pivot = r;
        }
        if (pivot != i) {
            swap(A[i], A[pivot]);
            swap(B[i], B[pivot]);
        }
        // Make pivot = 1
        long double div = A[i][i];
        for (int c = i; c < n; c++) A[i][c] /= div;
        B[i] /= div;
        // Eliminate
        for (int r = 0; r < n; r++) {
            if (r == i) continue;
            long double factor = A[r][i];
            for (int c = i; c < n; c++) {
                A[r][c] -= factor * A[i][c];
            }
            B[r] -= factor * B[i];
        }
    }
    return B;
}

int main() {
    // Read JSON input from file
    ifstream fin("catalog_assign.json");
    json j;
    fin >> j;

    int n = j["keys"]["n"];
    int k = j["keys"]["k"];
    vector<pair<long double,long double>> points;

    // Extract k points
    for (auto &el : j.items()) {
        if (el.key() == "keys") continue;
        int x = stoi(el.key());
        int base = stoi(el.value()["base"].get<string>());
        string val = el.value()["value"].get<string>();
        long long y = decodeBase(val, base);
        points.push_back({(long double)x, (long double)y});
    }
    sort(points.begin(), points.end());
    points.resize(k); // use only first k points

    int degree = k - 1;
    vector<vector<long double>> A(k, vector<long double>(k));
    vector<long double> B(k);

    for (int i = 0; i < k; i++) {
        long double x = points[i].first;
        long double y = points[i].second;
        B[i] = y;
        // highest degree first
        for (int j = 0; j < k; j++) {
            A[i][j] = pow(x, degree - j);
        }
    }

    vector<long double> coeffs = solveLinear(A,B);
    long double c = coeffs.back();
    cout << fixed << setprecision(0);
    cout << "Secret c = " << c << endl;
    return 0;
}
