# [BST P1] - Hashtag Trends

**Scenario**

The class group chat has gone wild with hashtags, and you are building the tracker that counts them. Every hashtag is a node in a binary search tree ordered by its text using strcmp, which is case-sensitive ASCII order. So #DSA, #Dsa and #dsa are three different trends, and uppercase sorts before lowercase.

Posting, counting and showing are already written. They all depend on one function that you write: the one that finds where a hashtag lives in the tree.

**Provided definitions**

typedef struct tag {
    char *text;
    int count;
    struct tag *left, *right;
} *TagTree;

char *copyName(const char *s);   /* returns a malloc'd copy of s */

**Your task: findLink**

TagTree *findLink(TagTree *root, const char *text);


