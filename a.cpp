#include <bits/stdc++.h>
using namespace std;

vector<int> ana_gr(string txt, string pat) {
  int n = txt.size(), m = pat.size();
  vector<int> ans;
  if (m > n) return ans;

  vector<int> freqP(256, 0), freqW(256, 0);

  for (int i = 0; i < m; i++) {
    freqP[(unsigned char)pat[i]]++;
    freqW[(unsigned char)txt[i]]++;
  }

  for (int i = m; i < n; i++) {
    if (freqP == freqW) ans.push_back(i - m);  // match found

    freqW[(unsigned char)txt[i]]++;
    freqW[(unsigned char)txt[i - m]]--;
  }

  if (freqP == freqW) ans.push_back(n - m);

  return ans;
}

int main() {
  vector<int> x = ana_gr("AAABABAA", "AABA");
  for (auto& i : x) {
    cout << i;
  }

  return 0;
}