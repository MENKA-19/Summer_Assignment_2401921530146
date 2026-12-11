class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
                int n = s.length();
        int m = t.length();
        
        if (n > m) return false;
        
        // pref[i] = earliest index in t where s[0...i] can form a subsequence
        vector<int> pref(n, m);
        int j = 0;
        for (int i = 0; i < n && j < m; ++j) {
            if (s[i] == t[j]) {
                pref[i] = j;
                i++;
            }
        }
        
        // suff[i] = latest index in t where s[i...n-1] can form a subsequence
        vector<int> suff(n, -1);
        j = m - 1;
        for (int i = n - 1; i >= 0 && j >= 0; --j) {
            if (s[i] == t[j]) {
                suff[i] = j;
                i--;
            }
        }
        
        // Check if replacing s[i] allows s to be a subsequence of t
        for (int i = 0; i < n; ++i) {
            int left_bound = (i == 0) ? -1 : pref[i - 1];
            int right_bound = (i == n - 1) ? m : suff[i + 1];
            
            // We need at least one character in t strictly between left_bound and right_bound
            if (left_bound < m && right_bound > -1 && right_bound - left_bound > 1) {
                return true;
            }
        }
        
        return false;

    }
};