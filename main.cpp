#include <bits/stdc++.h>
using namespace std;

enum Colour {
  G,
  B,
  Y,
  O,
  R,
  A,
};

string colourNames[] = {"G", "B", "Y", "O", "R", "A"};

ostream &operator<<(ostream &os, Colour c) { return os << colourNames[c]; }

bool operator==(Colour a, Colour b) {
  int x = a;
  int y = b;
  return x == y || x == A || y == A;
}

bool operator!=(Colour a, Colour b) { return !(a == b); }

bool check(const vector<vector<vector<Colour>>> &ele, int i, int j) {
  if (i > 0 && ele[i][j][0] != ele[i - 1][j][2])
    return false;
  if (j > 0 && ele[i][j][3] != ele[i][j - 1][1])
    return false;
  return true;
}

void solve(int pos, const vector<vector<Colour>> &ele,
           vector<vector<vector<Colour>>> &final_final, vector<int> &used,
           int &cnt) {
  if (pos == 9) {
    cout << "0-iwpdkew[fwekf" << endl;
    cnt++;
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
    return;
  }

  int i = pos / 3, j = pos % 3;
  for (int idx = 0; idx < 9; idx++) {
    if (used[idx])
      continue;
    for (int val = 0; val < 4; val++) {
      for (int k = 0; k < 4; k++) {
        final_final[i][j][k] = ele[idx][(k + val) % 4];
      }

      if (check(final_final, i, j)) {
        used[idx] = 1;
        solve(pos + 1, ele, final_final, used, cnt);
        used[idx] = 0;
      }
    }
  }
}

int main() {
  vector<vector<Colour>> ele;
  ele.push_back({G, B, R, B});
  ele.push_back({O, Y, G, B});
  ele.push_back({Y, B, Y, O});
  ele.push_back({Y, R, O, B});
  ele.push_back({G, O, R, Y});
  ele.push_back({R, G, O, B});
  ele.push_back({R, Y, O, G});
  ele.push_back({O, B, Y, B});
  ele.push_back({A, A, A, A});

  vector<vector<vector<Colour>>> final_final(
      3, vector<vector<Colour>>(3, vector<Colour>(4)));
  vector<int> used(9, 0);
  int solutions = 0;

  solve(0, ele, final_final, used, solutions);

  cout << solutions / 4 << endl;
  cout << "out of" << endl;
  cout << "9! * 4^8 = " << 9ll * 8 * 7 * 6 * 5 * 4 * 3 * 2 * 1 * (1 << 16)
       << endl;
  cout << "P(solving it on the first try) = "
       << (double)solutions / (9ll * 8 * 7 * 6 * 5 * 4 * 3 * 2 * 1 * (1 << 18))
       << endl;
  return 0;
}
