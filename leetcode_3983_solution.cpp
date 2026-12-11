class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int m = s.size(), n = t.size();
        const int INF = n + 1;

        vector<int> pre(m + 1, INF), suf(m + 1, -1);

        // pre[i]: chars of t consumed to greedily match s[0..i-1]
        pre[0] = 0;
        int j = 0;
        for (int i = 0; i < m; i++) {
            while (j < n && t[j] != s[i]) j++;
            if (j == n) break;          // remaining pre stay INF
            j++;
            pre[i + 1] = j;
        }

        // suf[i]: start index in t of the greedy right-to-left match of s[i..m-1]
        suf[m] = n;
        j = n - 1;
        for (int i = m - 1; i >= 0; i--) {
            while (j >= 0 && t[j] != s[i]) j--;
            if (j < 0) break;           // remaining suf stay -1
            suf[i] = j;
            j--;
        }

        for (int i = 0; i < m; i++) {
            if (pre[i] < suf[i + 1]) return true;
        }
        return false;
    }
};
