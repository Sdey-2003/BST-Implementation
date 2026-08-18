#include <stdio.h>
#include <stdlib.h>

struct Node {
    int key;
    struct Node *left;
    struct Node *right;
};


struct Node* createNode(int key) {
    struct Node* newNode;

    newNode = (struct Node*)malloc(sizeof(struct Node));

    newNode->key = key;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}


struct Node* insert(struct Node* root, int key) {

    if (root == NULL)
        return createNode(key);

    if (key < root->key)
        root->left = insert(root->left, key);
    else if (key > root->key)
        root->right = insert(root->right, key);

    return root;
}


void inorder(struct Node* root) {

    if (root != NULL) {
        inorder(root->left);
        printf("%d ", root->key);
        inorder(root->right);
    }
}


void preorder(struct Node* root) {

    if (root != NULL) {
        printf("%d ", root->key);
        preorder(root->left);
        preorder(root->right);
    }
}


void postorder(struct Node* root) {

    if (root != NULL) {
        postorder(root->left);
        postorder(root->right);
        printf("%d ", root->key);
    }
}


struct Node* search(struct Node* root, int key) {

    if (root == NULL || root->key == key)
        return root;

    if (key < root->key)
        return search(root->left, key);

    return search(root->right, key);
}

int main() {

    struct Node* root = NULL;

    int keys[] = {50, 30, 70, 20, 40, 60, 80, 10};
    int n = 8;
    int i;

  
    for (i = 0; i < n; i++) {
        root = insert(root, keys[i]);
    }


    printf("Inorder Traversal: ");
    inorder(root);

    printf("\nPreorder Traversal: ");
    preorder(root);

    printf("\nPostorder Traversal: ");
    postorder(root);


    if (search(root, 60) != NULL)
        printf("\n\nSearch 60: Key Found");
    else
        printf("\n\nSearch 60: Key Not Found");

  
    if (search(root, 90) != NULL)
        printf("\nSearch 90: Key Found");
    else
        printf("\nSearch 90: Key Not Found");

    return 0;
}