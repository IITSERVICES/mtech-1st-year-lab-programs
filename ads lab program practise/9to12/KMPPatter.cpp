#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Calculate LPS array
vector<int> computeLPS(string p) {
    int m = p.length();
    vector<int> lps(m, 0);
    int len = 0, i = 1;

    while (i < m) {
        if (p[i] == p[len]) {
            len++;
            lps[i] = len;
            i++;
        }
        else {
            if (len != 0)
                len = lps[len - 1];
            else {
                lps[i] = 0;
                i++;
            }
        }
    }
    return lps;
}

// KMP Search
void kmpSearch(string t, string p) {
    int n = t.length();
    int m = p.length();

    if (m == 0) return;

    vector<int> lps = computeLPS(p);
    int i = 0, j = 0;

    while (i < n) {
        if (t[i] == p[j]) {
            i++;
            j++;

            if (j == m) {
                cout << "Pattern found at index "
                     << i - j << endl;
                j = lps[j - 1];
            }
        }
        else {
            if (j != 0)
                j = lps[j - 1];
            else
                i++;
        }
    }
}

int main() {
    string text = "ABABDABACDABABCABAB";
    string pattern = "ABABCABAB";

    cout << "Text: " << text << endl;
    cout << "Pattern: " << pattern << endl;

    kmpSearch(text, pattern);

    return 0;
}