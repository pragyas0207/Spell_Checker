#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define ALPHABET_SIZE 26
#define WORD_LEN 50
#define MAX_SUGGESTIONS 10

// Trie Node structure
typedef struct TrieNode {
    struct TrieNode *children[ALPHABET_SIZE];
    int isEndOfWord;
} TrieNode;

// Function to create a new Trie Node
TrieNode* createNode() {
    TrieNode *node = (TrieNode*)malloc(sizeof(TrieNode));
    node->isEndOfWord = 0;
    for (int i = 0; i < ALPHABET_SIZE; i++)
        node->children[i] = NULL;
    return node;
}

// Convert a character to an index (0–25)
int getIndex(char c) {
    return tolower(c) - 'a';
}

// Insert a word into the Trie
void insert(TrieNode *root, const char *word) {
    TrieNode *curr = root;
    for (int i = 0; word[i]; i++) {
        if (!isalpha(word[i])) continue;
        int index = getIndex(word[i]);
        if (curr->children[index] == NULL)
            curr->children[index] = createNode();
        curr = curr->children[index];
    }
    curr->isEndOfWord = 1;
}

// Search for a word in the Trie
int search(TrieNode *root, const char *word) {
    TrieNode *curr = root;
    for (int i = 0; word[i]; i++) {
        if (!isalpha(word[i])) continue;
        int index = getIndex(word[i]);
        if (curr->children[index] == NULL)
            return 0;
        curr = curr->children[index];
    }
    return curr->isEndOfWord;
}

// Helper to check if node has any children
int hasChildren(TrieNode *node) {
    for (int i = 0; i < ALPHABET_SIZE; i++)
        if (node->children[i]) return 1;
    return 0;
}

// Remove a word from the Trie
int removeWord(TrieNode *root, const char *word, int depth) {
    if (!root) return 0;

    if (word[depth] == '\0') {
        if (root->isEndOfWord)
            root->isEndOfWord = 0;
        return !hasChildren(root);
    }

    int index = getIndex(word[depth]);
    if (removeWord(root->children[index], word, depth + 1)) {
        free(root->children[index]);
        root->children[index] = NULL;
        return !hasChildren(root) && !root->isEndOfWord;
    }
    return 0;
}

// Compute simple edit distance (Levenshtein)
int editDistance(const char *a, const char *b) {
    int lenA = strlen(a), lenB = strlen(b);
    int dp[lenA + 1][lenB + 1];

    for (int i = 0; i <= lenA; i++)
        for (int j = 0; j <= lenB; j++) {
            if (i == 0)
                dp[i][j] = j;
            else if (j == 0)
                dp[i][j] = i;
            else if (a[i - 1] == b[j - 1])
                dp[i][j] = dp[i - 1][j - 1];
            else {
                int insert = dp[i][j - 1];
                int del = dp[i - 1][j];
                int replace = dp[i - 1][j - 1];
                dp[i][j] = 1 + (insert < del ? (insert < replace ? insert : replace)
                                             : (del < replace ? del : replace));
            }
        }
    return dp[lenA][lenB];
}

// Traverse Trie and suggest similar words
void suggestHelper(TrieNode *root, char *buffer, int depth, const char *target, int *count) {
    if (*count >= MAX_SUGGESTIONS) return;

    if (root->isEndOfWord) {
        buffer[depth] = '\0';
        if (editDistance(buffer, target) <= 2) {
            printf("  👉 %s\n", buffer);
            (*count)++;
        }
    }

    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (root->children[i]) {
            buffer[depth] = 'a' + i;
            suggestHelper(root->children[i], buffer, depth + 1, target, count);
        }
    }
}

// Suggest similar words
void suggest(TrieNode *root, const char *target) {
    char buffer[WORD_LEN];
    int count = 0;
    printf("🔍 Suggestions for '%s':\n", target);
    suggestHelper(root, buffer, 0, target, &count);
    if (count == 0) printf("  (No close matches found)\n");
}

// Load dictionary from file
void loadDictionary(TrieNode *root, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("⚠️ Could not open %s. Starting with empty dictionary.\n", filename);
        return;
    }

    char word[WORD_LEN];
    while (fscanf(file, "%s", word) == 1)
        insert(root, word);

    fclose(file);
    printf("✅ Dictionary loaded successfully!\n");
}

// ------------------ MAIN ------------------
int main() {
    TrieNode *root = createNode();
    loadDictionary(root, "dictionary.txt");

    int choice;
    char word[WORD_LEN];

    while (1) {
        printf("\n--- Spell Checker ---\n");
        printf("1. Check word\n");
        printf("2. Add word\n");
        printf("3. Remove word\n");
        printf("4. Suggest corrections\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter word to check: ");
                scanf("%s", word);
                if (search(root, word))
                    printf("✅ '%s' is spelled correctly.\n", word);
                else
                    printf("❌ '%s' not found in dictionary.\n", word);
                break;

            case 2:
                printf("Enter word to add: ");
                scanf("%s", word);
                insert(root, word);
                printf("✅ '%s' added.\n", word);
                break;

            case 3:
                printf("Enter word to remove: ");
                scanf("%s", word);
                removeWord(root, word, 0);
                printf("🗑️ '%s' removed.\n", word);
                break;

            case 4:
                printf("Enter word: ");
                scanf("%s", word);
                suggest(root, word);
                break;

            case 5:
                printf("👋 Exiting...\n");
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }
}
