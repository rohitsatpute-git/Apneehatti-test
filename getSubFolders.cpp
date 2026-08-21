#include <bits/stdc++.h>
using namespace std;

/*
 * File Structure
 *
 * Maintain a directory tree (root is always "folder-1") and process:
 *   mkdir <parent> <child>     - create child under parent
 *   rmdir <folder>             - delete folder and its entire subtree
 *   count_subdir <folder>      - subtree size including <folder> itself
 *
 * Returns the results of every count_subdir query, in order.
 *
 * count_subdir includes the queried folder. Sample:
 *   folder-1 -> folder-2 -> (folder-3, folder-4)
 *   mkdir folder-1 folder-5
 *   count_subdir folder-2  -> 3   (folder-2, folder-3, folder-4)
 *   count_subdir folder-1  -> 5   (all five folders)
 */

// Paste this function into the HackerRank editor.
vector<int> getSubFolders(vector<vector<string>> existingStructureEdges,
                          vector<string> queries) {
    unordered_map<string, vector<string>> children;
    unordered_map<string, string> parentOf;

    for (const auto& edge : existingStructureEdges) {
        if (edge.size() < 2) {
            continue;
        }
        children[edge[0]].push_back(edge[1]);
        parentOf[edge[1]] = edge[0];
    }

    function<int(const string&)> subtreeSize = [&](const string& folder) -> int {
        int total = 1;
        auto it = children.find(folder);
        if (it == children.end()) {
            return total;
        }
        for (const string& child : it->second) {
            total += subtreeSize(child);
        }
        return total;
    };

    vector<int> answers;
    answers.reserve(queries.size());

    for (const string& query : queries) {
        stringstream ss(query);
        string op;
        ss >> op;
        if (op.empty()) {
            continue;
        }

        if (op == "mkdir") {
            string parent, child;
            ss >> parent >> child;
            children[parent].push_back(child);
            parentOf[child] = parent;
        } else if (op == "rmdir") {
            string folder;
            ss >> folder;
            // Detach from parent so the whole subtree becomes unreachable.
            auto pit = parentOf.find(folder);
            if (pit != parentOf.end()) {
                auto cit = children.find(pit->second);
                if (cit != children.end()) {
                    auto& siblings = cit->second;
                    siblings.erase(remove(siblings.begin(), siblings.end(), folder),
                                   siblings.end());
                }
                parentOf.erase(pit);
            }
        } else if (op == "count_subdir") {
            string folder;
            ss >> folder;
            answers.push_back(subtreeSize(folder));
        }
    }

    return answers;
}

string ltrim(const string& str) {
    string s(str);
    s.erase(s.begin(), find_if(s.begin(), s.end(),
                               [](unsigned char ch) { return !isspace(ch); }));
    return s;
}

string rtrim(const string& str) {
    string s(str);
    s.erase(find_if(s.rbegin(), s.rend(),
                    [](unsigned char ch) { return !isspace(ch); })
                .base(),
            s.end());
    return s;
}

vector<string> split(const string& str) {
    vector<string> tokens;
    string::size_type start = 0;
    string::size_type end = 0;
    while ((end = str.find(" ", start)) != string::npos) {
        tokens.push_back(str.substr(start, end - start));
        start = end + 1;
    }
    tokens.push_back(str.substr(start));
    return tokens;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ofstream* fout = nullptr;
    ostream* out = &cout;
    if (const char* path = getenv("OUTPUT_PATH")) {
        fout = new ofstream(path);
        out = fout;
    }

    string firstLine;
    if (!getline(cin, firstLine)) {
        return 0;
    }
    vector<string> nm = split(rtrim(firstLine));
    int n = stoi(nm[0]);
    int m = nm.size() > 1 ? stoi(nm[1]) : 2;

    vector<vector<string>> existingStructureEdges(n, vector<string>(m));
    for (int i = 0; i < n; i++) {
        string row;
        getline(cin, row);
        vector<string> parts = split(rtrim(row));
        for (int j = 0; j < m && j < static_cast<int>(parts.size()); j++) {
            existingStructureEdges[i][j] = parts[j];
        }
    }

    string qLine;
    getline(cin, qLine);
    int q = stoi(ltrim(rtrim(qLine)));

    vector<string> queries(q);
    for (int i = 0; i < q; i++) {
        getline(cin, queries[i]);
    }

    vector<int> result = getSubFolders(existingStructureEdges, queries);
    for (int value : result) {
        *out << value << '\n';
    }

    if (fout) {
        fout->close();
        delete fout;
    }
    return 0;
}
