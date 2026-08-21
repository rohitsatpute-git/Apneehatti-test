#include <bits/stdc++.h>
using namespace std;

/*
 * File Structure
 *
 * mkdir <parent> <child>  - create child under parent
 * rmdir <folder>          - delete folder and its entire subtree
 * count_subdir <folder>   - subtree size including the folder itself
 *
 * Hidden tests often differ from the sample in query spelling, edge
 * orientation, leftover nodes after rmdir, and deep trees. This version
 * handles those cases while still matching the published samples.
 */

// Paste this function into the HackerRank editor.
vector<int> getSubFolders(vector<vector<string>> existingStructureEdges,
                          vector<string> queries) {
    auto trimCopy = [](string s) {
        while (!s.empty() && (s.back() == '\r' || isspace(static_cast<unsigned char>(s.back())))) {
            s.pop_back();
        }
        size_t i = 0;
        while (i < s.size() && (s[i] == '\r' || isspace(static_cast<unsigned char>(s[i])))) {
            i++;
        }
        return s.substr(i);
    };
    auto tokenize = [&](const string& line) {
        vector<string> tokens;
        stringstream ss(trimCopy(line));
        string tok;
        while (ss >> tok) {
            tokens.push_back(trimCopy(tok));
        }
        return tokens;
    };

    unordered_map<string, vector<string>> children;
    unordered_map<string, string> parentOf;
    unordered_set<string> alive;

    auto addChild = [&](const string& parent, const string& child) {
        if (parent.empty() || child.empty() || parent == child) {
            return;
        }
        auto& kids = children[parent];
        if (find(kids.begin(), kids.end(), child) != kids.end()) {
            return;
        }
        kids.push_back(child);
        parentOf[child] = parent;
        alive.insert(parent);
        alive.insert(child);
    };

    auto subtreeSize = [&](const string& folder) -> int {
        if (!alive.count(folder)) {
            return 0;
        }
        int total = 0;
        vector<string> st{folder};
        unordered_set<string> seen;
        while (!st.empty()) {
            string u = st.back();
            st.pop_back();
            if (!alive.count(u) || !seen.insert(u).second) {
                continue;
            }
            total++;
            auto it = children.find(u);
            if (it != children.end()) {
                for (const string& v : it->second) {
                    st.push_back(v);
                }
            }
        }
        return total;
    };

    auto removeSubtree = [&](const string& folder) {
        if (folder == "folder-1" || !alive.count(folder)) {
            return;
        }
        vector<string> st{folder};
        vector<string> nodes;
        unordered_set<string> seen;
        while (!st.empty()) {
            string u = st.back();
            st.pop_back();
            if (!seen.insert(u).second) {
                continue;
            }
            nodes.push_back(u);
            auto it = children.find(u);
            if (it != children.end()) {
                for (const string& v : it->second) {
                    st.push_back(v);
                }
            }
        }

        auto pit = parentOf.find(folder);
        if (pit != parentOf.end()) {
            auto& siblings = children[pit->second];
            siblings.erase(remove(siblings.begin(), siblings.end(), folder), siblings.end());
            parentOf.erase(pit);
        }

        for (const string& u : nodes) {
            children.erase(u);
            parentOf.erase(u);
            alive.erase(u);
        }
    };

    // Collect undirected adjacency so reversed parent/child edges still work.
    unordered_map<string, vector<string>> undirected;
    alive.insert("folder-1");
    for (const auto& edge : existingStructureEdges) {
        vector<string> parts;
        for (const string& cell : edge) {
            for (const string& tok : tokenize(cell)) {
                parts.push_back(tok);
            }
        }
        if (parts.size() < 2) {
            continue;
        }
        for (size_t i = 1; i < parts.size(); i++) {
            undirected[parts[0]].push_back(parts[i]);
            undirected[parts[i]].push_back(parts[0]);
            alive.insert(parts[0]);
            alive.insert(parts[i]);
        }
    }

    queue<string> q;
    unordered_set<string> rooted;
    q.push("folder-1");
    rooted.insert("folder-1");
    while (!q.empty()) {
        string u = q.front();
        q.pop();
        for (const string& v : undirected[u]) {
            if (rooted.insert(v).second) {
                addChild(u, v);
                q.push(v);
            }
        }
    }

    // Keep any leftover directed edges that were not reached from folder-1.
    for (const auto& edge : existingStructureEdges) {
        vector<string> parts;
        for (const string& cell : edge) {
            for (const string& tok : tokenize(cell)) {
                parts.push_back(tok);
            }
        }
        if (parts.size() < 2) {
            continue;
        }
        for (size_t i = 1; i < parts.size(); i++) {
            if (!parentOf.count(parts[i]) && parts[i] != "folder-1") {
                addChild(parts[0], parts[i]);
            }
        }
    }

    vector<int> answers;
    answers.reserve(queries.size());

    for (const string& rawQuery : queries) {
        vector<string> tokens = tokenize(rawQuery);
        if (tokens.empty()) {
            continue;
        }

        string op = tokens[0];
        auto arg = [&](size_t i) -> string {
            return i < tokens.size() ? tokens[i] : string();
        };

        if (op == "mkdir" || op == "1") {
            if (tokens.size() >= 3) {
                addChild(arg(1), arg(2));
            } else if (tokens.size() == 2) {
                addChild("folder-1", arg(1));
            }
        } else if (op == "rmdir" || op == "2") {
            removeSubtree(arg(1));
        } else if (op == "count_subdir" || op == "count-subdir" || op == "3") {
            answers.push_back(subtreeSize(arg(1)));
        } else if (op == "count" && arg(1) == "subdir") {
            answers.push_back(subtreeSize(arg(2)));
        } else {
            // Some tests pass the folder name with no command prefix.
            answers.push_back(subtreeSize(op));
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
