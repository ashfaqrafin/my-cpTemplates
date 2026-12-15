#include <string>
#include <vector>

// ============================= Alphabet Trie =============================
// Multiset of lowercase words ('a' to 'z').

struct Trie {
    struct Node {
        int next[26];
        int count = 0;     // stored words that pass through this node
        int endCount = 0;  // stored words that end at this node

        Node() {
            for (int i = 0; i < 26; ++i) next[i] = -1;
        }
    };

    std::vector<Node> nodes;

    Trie() {
        nodes.emplace_back();
    }

    void insert(const std::string& word) {
        int node = 0;
        ++nodes[node].count;
        for (char character : word) {
            int c = character - 'a';
            if (nodes[node].next[c] == -1) {
                nodes[node].next[c] = static_cast<int>(nodes.size());
                nodes.emplace_back();
            }
            node = nodes[node].next[c];
            ++nodes[node].count;
        }
        ++nodes[node].endCount;
    }

    // Removes one copy of word. Returns false if word is not stored.
    bool erase(const std::string& word) {
        if (countWord(word) == 0) return false;

        int node = 0;
        --nodes[node].count;
        for (char character : word) {
            node = nodes[node].next[character - 'a'];
            --nodes[node].count;
        }
        --nodes[node].endCount;
        return true;
    }

    // Node reached by following prefix from the root, or -1.
    int walk(const std::string& prefix) const {
        int node = 0;
        for (char character : prefix) {
            int c = character - 'a';
            if (nodes[node].next[c] == -1) return -1;
            node = nodes[node].next[c];
        }
        return node;
    }

    // True if word itself was inserted (a longer word does not count).
    bool contains(const std::string& word) const {
        return countWord(word) > 0;
    }

    // Number of stored copies of word.
    int countWord(const std::string& word) const {
        int node = walk(word);
        return node == -1 ? 0 : nodes[node].endCount;
    }

    // Number of stored words that start with prefix ("" counts all).
    int countWithPrefix(const std::string& prefix) const {
        int node = walk(prefix);
        return node == -1 ? 0 : nodes[node].count;
    }
};


// ============================ Binary (XOR) Trie ============================
// Multiset of non-negative integers below 2^bits.
// Use bits = 30 for values up to 1e9 and bits = 60 for values up to 1e18.

struct BinaryTrie {
    struct Node {
        int next[2] = {-1, -1};
        int count = 0;  // stored values below this node
    };

    int bits;
    std::vector<Node> nodes;

    explicit BinaryTrie(int bits = 30) : bits(bits), nodes(1) {}

    int size() const {
        return nodes[0].count;
    }

    void insert(long long value) {
        add(value, 1);
    }

    // Removes one copy of value. Returns false if value is not stored.
    bool erase(long long value) {
        if (count(value) == 0) return false;
        add(value, -1);
        return true;
    }

    // Number of stored copies of value.
    int count(long long value) const {
        if (value < 0 || (value >> bits) != 0) return 0;

        int node = 0;
        for (int b = bits - 1; b >= 0; --b) {
            node = nodes[node].next[(value >> b) & 1];
            if (node == -1) return 0;
        }
        return nodes[node].count;
    }

    // Largest (value ^ x) over stored values. Returns -1 if empty.
    long long maxXor(long long x) const {
        return bestXor(x, true);
    }

    // Smallest (value ^ x) over stored values. Returns -1 if empty.
    long long minXor(long long x) const {
        return bestXor(x, false);
    }

    // Number of stored values with (value ^ x) < limit.
    int countXorLess(long long x, long long limit) const {
        long long xHigh = x >> bits;
        long long limitHigh = limit >> bits;
        if (xHigh != limitHigh) return xHigh < limitHigh ? size() : 0;

        int result = 0;
        int node = 0;
        for (int b = bits - 1; b >= 0 && node != -1; --b) {
            int xBit = (x >> b) & 1;
            int limitBit = (limit >> b) & 1;
            if (limitBit == 1) {
                // Values with the same bit as x give a 0 here, so they are smaller.
                int smaller = nodes[node].next[xBit];
                if (smaller != -1) result += nodes[smaller].count;
                node = nodes[node].next[xBit ^ 1];
            } else {
                node = nodes[node].next[xBit];
            }
        }
        return result;
    }

private:
    void add(long long value, int times) {
        int node = 0;
        nodes[node].count += times;
        for (int b = bits - 1; b >= 0; --b) {
            int bit = (value >> b) & 1;
            if (nodes[node].next[bit] == -1) {
                nodes[node].next[bit] = static_cast<int>(nodes.size());
                nodes.emplace_back();
            }
            node = nodes[node].next[bit];
            nodes[node].count += times;
        }
    }

    long long bestXor(long long x, bool maximize) const {
        if (size() == 0) return -1;

        long long value = 0;
        int node = 0;
        for (int b = bits - 1; b >= 0; --b) {
            int wanted = static_cast<int>((x >> b) & 1) ^ (maximize ? 1 : 0);
            int child = nodes[node].next[wanted];
            if (child == -1 || nodes[child].count == 0) {
                wanted ^= 1;
                child = nodes[node].next[wanted];
            }
            if (wanted) value |= 1LL << b;
            node = child;
        }
        return value ^ x;
    }
};
