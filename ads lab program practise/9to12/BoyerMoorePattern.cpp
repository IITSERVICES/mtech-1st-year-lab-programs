#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

const int ALPHABET_SIZE = 256;

// Create bad character table
void badCharHeuristic(string pattern, vector<int>& badChar) {
    int m = pattern.size();

    fill(badChar.begin(), badChar.end(), -1);

    for (int i = 0; i < m; i++)
        badChar[(unsigned char)pattern[i]] = i;
}

// Boyer Moore search
void boyerMooreSearch(string text, string pattern) {
    int n = text.size();
    int m = pattern.size();

    if (m == 0 || m > n) {
        cout << "Pattern not found";
        return;
    }

    vector<int> badChar(ALPHABET_SIZE);
    badCharHeuristic(pattern, badChar);

    int shift = 0;

    while (shift <= n - m) {
        int j = m - 1;

        while (j >= 0 && pattern[j] == text[shift + j])
            j--;

        if (j < 0) {
            cout << "Pattern found at index " << shift << endl;
            shift++;
        }
        else {
            shift += max(1, j -
                badChar[(unsigned char)text[shift + j]]);
        }
    }
}

int main() {
    string text, pattern;

    cout << "Enter text: ";
    getline(cin, text);

    cout << "Enter pattern: ";
    getline(cin, pattern);

    boyerMooreSearch(text, pattern);

    return 0;
}