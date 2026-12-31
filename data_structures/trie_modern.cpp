/**
 * @file
 *
 * @author Anmol3299
 * \brief A basic implementation of trie class to store only lower-case strings.
 */
#include <array>      // for std::array
#include <cassert>    // for assert
#include <iostream>   // for io operations
#include <memory>     // for std::shared_ptr<>
#include <stdexcept>  // for std::runtime_error
#include <string>     // for std::string class

/**
 * A basic implementation of trie class to store only lower-case strings.
 * You can extend the implementation to all the ASCII characters by changing the
 * value of @ ALPHABETS to 128.
 */
class Trie {
 private:
    static constexpr size_t ALPHABETS = 26;

    /**
     * Structure of trie node.
     * This struct doesn't need a constructor as we are initializing using
     * intializer list which is more efficient than if we had done so with
     * constructor.
     */
    struct TrieNode {
        // An array of pointers of size 26 which tells if a character of word is
        // present or not.
        std::array<std::shared_ptr<TrieNode>, ALPHABETS> character{};

        bool isEndOfWord{false};
    };

    /**
     * Function to check if a node has some children which can form words.
     * @param node whose character array of pointers need to be checked for
     * children.
     * @return `true` if a child is found
     * @return `false` if a child is not found
     */
    inline static bool hasChildren(const std::shared_ptr<TrieNode>& node) {
        for (size_t i = 0; i < ALPHABETS; i++) {
            if (node->character[i]) {
                return true;
            }
        }
        return false;
    }

    /**
     * @brief Remove a stored word and prune unused nodes on the way back.
     * @param word word to remove
     * @param curr node for the first index characters
     * @param index number of characters already matched
     * @return The root or a node still used by a word, otherwise nullptr.
     * @throws std::runtime_error if the word is absent.
     */
    std::shared_ptr<TrieNode> removeWordHelper(const std::string& word,
                                               std::shared_ptr<TrieNode> curr,
                                               size_t index) {
        if (index == word.size()) {
            if (!curr->isEndOfWord) {
                throw std::runtime_error("Word not found.");
            }
            curr->isEndOfWord = false;
        } else {
            const size_t idx = word[index] - 'a';
            if (!curr->character[idx]) {
                throw std::runtime_error("Word not found.");
            }
            curr->character[idx] =
                removeWordHelper(word, curr->character[idx], index + 1);
        }

        // Keep the root even when the trie becomes empty.
        if (index == 0 || curr->isEndOfWord || hasChildren(curr)) {
            return curr;
        }
        return nullptr;
    }

 public:
    /// constructor to initialise the root of the trie.
    Trie() : m_root(std::make_shared<TrieNode>()) {}

    /**
     * Insert a word into the trie.
     * @param word which needs to be inserted into the string.
     */
    void insert(const std::string& word) {
        auto curr = m_root;
        for (char ch : word) {
            size_t index = ch - 'a';

            // if a node for current word is not already present in trie, create
            // a new node for it.
            if (!curr->character[index]) {
                curr->character[index] = std::make_shared<TrieNode>();
            }

            curr = curr->character[index];
        }
        curr->isEndOfWord = true;
    }

    /**
     * Search if a word is present in trie or not.
     * @param word which is needed to be searched in the trie.
     * @return True if the word is found in trie and isEndOfWord is set to true.
     * @return False if word is not found in trie or isEndOfWord is set to
     * false.
     */
    bool search(const std::string& word) {
        auto curr = m_root;
        for (char ch : word) {
            size_t index = ch - 'a';

            // if any node for a character is not found, then return that the
            // word cannot be formed.
            if (!curr->character[index]) {
                return false;
            }
            curr = curr->character[index];
        }
        return curr->isEndOfWord;
    }

    // Function to remove the word which calls the helper function.
    void removeWord(const std::string& word) {
        m_root = removeWordHelper(word, m_root, 0);
    }

 private:
    // data member to store the root of the trie.
    std::shared_ptr<TrieNode> m_root;
};

/** @brief Check deletion of shared prefixes and reuse of an empty trie. */
static void test() {
    Trie trie;
    trie.insert("apple");
    bool threw = false;
    try {
        trie.removeWord("app");
    } catch (const std::runtime_error&) {
        threw = true;
    }
    assert(threw);
    assert(trie.search("apple"));

    trie.insert("app");
    trie.removeWord("apple");
    assert(trie.search("app"));
    assert(!trie.search("apple"));
    trie.removeWord("app");
    assert(!trie.search("app"));
    trie.insert("new");
    assert(trie.search("new"));
}

/**
 * Main function
 */
int main() {
    test();
    Trie trie;
    trie.insert("hel");
    trie.insert("hello");
    trie.removeWord("hel");
    std::cout << trie.search("hello") << '\n';

    return 0;
}
