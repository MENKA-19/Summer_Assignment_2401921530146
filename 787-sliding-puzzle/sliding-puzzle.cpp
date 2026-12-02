class Solution {
public:
    int slidingPuzzle(vector<vector<int>>& board) {
        string target = "123450";
        string start = "";
        
        // Flatten the 2x3 board into a 6-character string
        for (int i = 0; i < 2; ++i) {
            for (int j = 0; j < 3; ++j) {
                start += to_string(board[i][j]);
            }
        }
        
        // Valid swap indices in the 1D string for each 0-indexed position on a 2x3 grid
        vector<vector<int>> neighbors = {
            {1, 3},       // index 0 (top-left)
            {0, 2, 4},    // index 1 (top-middle)
            {1, 5},       // index 2 (top-right)
            {0, 4},       // index 3 (bottom-left)
            {1, 3, 5},    // index 4 (bottom-middle)
            {2, 4}        // index 5 (bottom-right)
        };
        
        queue<string> q;
        unordered_set<string> visited;
        
        q.push(start);
        visited.insert(start);
        
        int moves = 0;
        
        while (!q.empty()) {
            int size = q.size();
            while (size--) {
                string curr = q.front();
                q.pop();
                
                if (curr == target) {
                    return moves;
                }
                
                int zeroIdx = curr.find('0');
                for (int nextIdx : neighbors[zeroIdx]) {
                    string nextState = curr;
                    swap(nextState[zeroIdx], nextState[nextIdx]);
                    
                    if (visited.find(nextState) == visited.end()) {
                        visited.insert(nextState);
                        q.push(nextState);
                    }
                }
            }
            moves++;
        }
        
        return -1;
    }
};