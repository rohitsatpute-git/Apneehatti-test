#define main unused_stdin_main
#include "getSubFolders.cpp"
#undef main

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

    expectEq(
        getSubFolders(
            {{"folder-2", "folder-1"}, {"folder-3", "folder-2"}, {"folder-4", "folder-2"}},
            {"count_subdir folder-2", "count_subdir folder-1"}),
        {3, 4},
        "reversed-edges");

    expectEq(
        getSubFolders(
            {{"folder-1", "a"}, {"a", "e"}, {"e", "f"}},
            {"rmdir e", "count_subdir e", "count_subdir f", "count_subdir a"}),
        {0, 0, 1},
        "count-after-rmdir");

    expectEq(
        getSubFolders(
            {{"folder-1", "a"}, {"a", "e"}, {"e", "f"}},
            {"rmdir e", "mkdir a e", "count_subdir a", "count_subdir e"}),
        {2, 1},
        "reuse-name-after-rmdir");

    expectEq(
        getSubFolders(
            {{"folder-1", "folder-2"}, {"folder-2", "folder-3"}, {"folder-2", "folder-4"}},
            {"mkdir folder-1 folder-5\r", "count_subdir folder-2\r", "count_subdir folder-1\r"}),
        {3, 5},
        "crlf-queries");

    expectEq(
        getSubFolders(
            {{"folder-1", "folder-2"}, {"folder-2", "folder-3"}, {"folder-2", "folder-4"}},
            {"mkdir folder-1 folder-5", "folder-2", "folder-1"}),
        {3, 5},
        "bare-folder-queries");

    expectEq(
        getSubFolders(
            {{"folder-1", "folder-2"}, {"folder-2", "folder-3"}, {"folder-2", "folder-4"}},
            {"1 folder-1 folder-5", "3 folder-2", "3 folder-1"}),
        {3, 5},
        "numeric-ops");

    expectEq(
        getSubFolders(
            {{"folder-1", "a"},
             {"folder-1", "b"},
             {"folder-1", "c"},
             {"a", "d"},
             {"a", "e"},
             {"e", "f"},
             {"c", "g"}},
            {"mkdir d h", "rmdir e", "count subdir a"}),
        {3},
        "count-subdir-space");

    vector<vector<string>> chain;
    for (int i = 1; i < 200; i++) {
        chain.push_back({"n" + to_string(i), "n" + to_string(i + 1)});
    }
    chain[0][0] = "folder-1";
    expectEq(getSubFolders(chain, {"count_subdir folder-1", "count_subdir n200"}), {200, 1},
             "deep-chain");

    expectEq(
        getSubFolders(
            {{"folder-1 a b c"}},
            {"count_subdir folder-1"}),
        {4},
        "packed-edge-row");

    cout << "All tests passed\n";
    return 0;
}
