#include <bits/stdc++.h>
using namespace std;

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

static void expectEq(const vector<int>& got, const vector<int>& want, const string& name) {
    if (got != want) {
        cerr << "FAIL " << name << "\n  got:  ";
        for (int x : got) cerr << x << ' ';
        cerr << "\n  want: ";
        for (int x : want) cerr << x << ' ';
        cerr << "\n";
        exit(1);
    }
    cout << "PASS " << name << "\n";
}

int main() {
    expectEq(
        getSubFolders(
            {{"folder-1", "folder-2"}, {"folder-2", "folder-3"}, {"folder-2", "folder-4"}},
            {"mkdir folder-1 folder-5", "count_subdir folder-2", "count_subdir folder-1"}),
        {3, 5},
        "sample-0");

    expectEq(
        getSubFolders(
            {{"folder-1", "a"},
             {"folder-1", "b"},
             {"folder-1", "c"},
             {"a", "d"},
             {"a", "e"},
             {"e", "f"},
             {"c", "g"}},
            {"mkdir d h", "rmdir e", "count_subdir a"}),
        {3},
        "rmdir-subtree");

    expectEq(
        getSubFolders(
            {{"folder-1", "a"}},
            {"count_subdir a", "count_subdir folder-1"}),
        {1, 2},
        "leaf-and-root");

    expectEq(
        getSubFolders(
            {{"folder-1", "a"}},
            {"mkdir a b", "mkdir b c", "count_subdir a", "count_subdir b"}),
        {3, 2},
        "nested-mkdir");

    expectEq(
        getSubFolders(
            {{"folder-1", "a"}, {"folder-1", "b"}, {"a", "c"}, {"b", "d"}},
            {"rmdir a", "count_subdir folder-1", "count_subdir b"}),
        {3, 2},
        "rmdir-sibling");

    cout << "All tests passed\n";
    return 0;
}
