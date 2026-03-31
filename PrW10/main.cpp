#include <iostream>
#include <vector>
#include <iomanip>
#include <cmath>

using namespace std;

int main() {
    int n, m;
    cout << "Enter number of X values: ";
    cin >> n;
    cout << "Enter number of Y values: ";
    cin >> m;

    if (n <= 0 || m <= 0 || n > 20 || m > 20) {
        cout << "Invalid size\n";
        return 0;
    }

    vector<double> X(n), Y(m);
    vector<vector<double>> p(n, vector<double>(m));

    cout << "Enter X values:\n";
    for (int i = 0; i < n; i++) cin >> X[i];

    cout << "Enter Y values:\n";
    for (int j = 0; j < m; j++) cin >> Y[j];

    cout << "Enter probability matrix:\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            cin >> p[i][j];
            if (p[i][j] < 0) {
                cout << "Invalid probability\n";
                return 0;
            }
        }

    double total = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            total += p[i][j];

    if (abs(total - 1.0) > 1e-6) {
        cout << "Sum of probabilities must be 1\n";
        return 0;
    }

    vector<double> px(n, 0), py(m, 0);

    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            px[i] += p[i][j];
            py[j] += p[i][j];
        }

    cout << fixed << setprecision(4);

    cout << "\nDistribution of X:\n";
    for (int i = 0; i < n; i++)
        cout << "P(X=" << X[i] << ") = " << px[i] << endl;

    cout << "\nDistribution of Y:\n";
    for (int j = 0; j < m; j++)
        cout << "P(Y=" << Y[j] << ") = " << py[j] << endl;

    double mx = 0, my = 0;
    for (int i = 0; i < n; i++) mx += X[i] * px[i];
    for (int j = 0; j < m; j++) my += Y[j] * py[j];

    double dx = 0, dy = 0;
    for (int i = 0; i < n; i++) dx += X[i] * X[i] * px[i];
    for (int j = 0; j < m; j++) dy += Y[j] * Y[j] * py[j];

    dx -= mx * mx;
    dy -= my * my;

    double exy = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            exy += X[i] * Y[j] * p[i][j];

    double cov = exy - mx * my;
    double corr = cov / sqrt(dx * dy);

    cout << "\nM(X) = " << mx << endl;
    cout << "D(X) = " << dx << endl;
    cout << "M(Y) = " << my << endl;
    cout << "D(Y) = " << dy << endl;
    cout << "Cov(X,Y) = " << cov << endl;
    cout << "Correlation = " << corr << endl;

    int y_index, x_index;

    cout << "\nEnter index of Y for conditional X|Y (0..." << m - 1 << "): ";
    cin >> y_index;

    if (y_index < 0 || y_index >= m || py[y_index] == 0) {
        cout << "Invalid index\n";
        return 0;
    }

    cout << "\nDistribution of X|Y:\n";
    double mx_cond = 0;
    for (int i = 0; i < n; i++) {
        double val = p[i][y_index] / py[y_index];
        cout << "P(X=" << X[i] << "|Y=" << Y[y_index] << ") = " << val << endl;
        mx_cond += X[i] * val;
    }
    cout << "M(X|Y) = " << mx_cond << endl;

    cout << "\nEnter index of X for conditional Y|X (0..." << n - 1 << "): ";
    cin >> x_index;

    if (x_index < 0 || x_index >= n || px[x_index] == 0) {
        cout << "Invalid index\n";
        return 0;
    }

    cout << "\nDistribution of Y|X:\n";
    double my_cond = 0;
    for (int j = 0; j < m; j++) {
        double val = p[x_index][j] / px[x_index];
        cout << "P(Y=" << Y[j] << "|X=" << X[x_index] << ") = " << val << endl;
        my_cond += Y[j] * val;
    }
    cout << "M(Y|X) = " << my_cond << endl;

    return 0;
}