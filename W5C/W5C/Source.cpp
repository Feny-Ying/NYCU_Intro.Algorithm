#include <iostream>
#include <vector>
#include <string>

using namespace std;

#define mod 1000000007


vector<vector<long long int>> multiply(const vector<vector<long long int>>& a, const vector<vector<long long int>>& b) {
    vector<vector<long long int>> result(26, vector<long long int>(26, 0));
    for (int i = 0; i < 26; ++i) {
        for (int j = 0; j < 26; ++j) {
            for (int k = 0; k < 26; ++k) {
                result[i][j] = (result[i][j] + a[i][k] * b[k][j]) % mod;
            }
        }
    }
    return result;
}


vector<vector<long long int>> matrix_power(vector<vector<long long int>>& matrix, int m, vector<long long int> str) {
    vector<vector<long long int>> result(26, vector<long long int>(26, 0));


    for (int i = 0; i < 26; ++i) {
        result[i][i] = 1;
    }
    if (m == 0)	return result;
    vector<vector<long long int>> base = matrix_power(matrix, m / 2, str);

    base = multiply(base, base);
    if (m % 2 == 1)		return multiply(base, matrix);
    else	return base;

}


int main() {
    int n, m, k;
    cin >> n >> m;
    vector<long long int> str(26, 0);


    for (int i = 0; i < n; i++) {
        char val;
        cin >> val;
        str[val - 'a']++;
    }

    cin >> k;
    vector<string> table(26);
    for (int i = 0; i < k; i++) {
        string derived;
        cin >> derived;
        table[i] = derived;
    }


    vector<vector<long long int>> matrix(26, vector<long long int>(26, 0));
    for (int i = 0; i < 26; i++) {
        for (int j = 0; j < table[i].length(); j++) {
            matrix[table[i][j] - 'a'][i]++;
        }
    }


    matrix = matrix_power(matrix, m, str);


    long long int count = 0;
    for (int j = 0; j < 26; j++) {
        for (int k = 0; k < 26; k++) {
            count += matrix[j][k] * str[k];
        }
    }

    cout << count % mod << endl;
    return 0;
}