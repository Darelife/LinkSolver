#include <algorithm>
#include <bits/stdc++.h>
using namespace std;

enum Colour {
  Green,
  Blue,
  Yellow,
  Orange,
  Red,
  Any,
};

bool operator==(Colour a, Colour b) {
  int x = a;
  int y = b;
  return x == y || x == Any || y == Any;
}

bool operator!=(Colour a, Colour b) { return !(a == b); }

bool check(vector<vector<vector<Colour>>> ele) {
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (i > 0 && ele[i][j][0] != ele[i - 1][j][2])
        return false;
      if (j > 0 && ele[i][j][3] != ele[i][j - 1][1])
        return false;
    }
  }
  return true;
}

int main() {
  vector<vector<Colour>> ele;
  ele.push_back({Green, Blue, Red, Blue});
  ele.push_back({Orange, Yellow, Green, Blue});
  ele.push_back({Yellow, Blue, Yellow, Orange});
  ele.push_back({Yellow, Red, Orange, Blue});
  ele.push_back({Green, Orange, Red, Yellow});
  ele.push_back({Red, Green, Orange, Blue});
  ele.push_back({Red, Yellow, Orange, Green});
  ele.push_back({Orange, Blue, Yellow, Blue});
  ele.push_back({Any, Any, Any, Any});

  sort(ele.begin(), ele.end());

  for (bool next = true; next;
       next = next_permutation(ele.begin(), ele.end())) {
    for (int i = 0; i < (1 << 18); i++) {
      // 2 bits per index (cuz 4 possible rotations)
      vector<vector<Colour>> final;
      for (int j = 0; j < 9; j++) {
        int val = (i & ((1 << (2 * j)) | (1 << (2 * j + 1))));
        val >>= 2 * j;
        vector<Colour> t(4);
        for (int k = 0; k < 4; k++) {
          t[k] = ele[j][(k + val) % 4];
        }
        final.push_back(t);
      }

      vector<vector<vector<Colour>>> final_final(3, vector<vector<Colour>>(3));

      for (int i = 0; i < 9; i++) {
        final_final[i / 3][i % 3] = final[i];
      }

      if (check(final_final)) {
        cout << "Found a solution!" << endl;
        for (int i = 0; i < 3; i++) {
          for (int j = 0; j < 3; j++) {
            cout << "[";
            for (int k = 0; k < 4; k++) {
              cout << final_final[i][j][k];
              if (k != 3)
                cout << ", ";
            }
            cout << "]";
            if (j != 2)
              cout << ", ";
          }
          cout << endl;
        }
      }
    }
  }

  return 0;
}
