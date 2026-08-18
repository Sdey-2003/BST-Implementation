#include <stdio.h>
#include <stdlib.h>

/* Structure of BST Node */
struct Node {
    int data;
    struct Node *left;
    struct Node *right;
};

/* Create a new node */
struct Node* createNode(int data)
{
    struct Node *newNode;

    newNode = (struct Node*)malloc(sizeof(struct Node));

    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}


struct Node* insert(struct Node *root, int data)
{
    if (root == NULL)
        return createNode(data);

    if (data < root->data)
        root->left = insert(root->left, data);

    else if (data > root->data)
        root->right = insert(root->right, data);

    return root;
}


void inorder(struct Node *root)
{
    if (root != NULL)
    {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}


void preorder(struct Node *root)
{
    if (root != NULL)
    {
        printf("%d ", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}


void postorder(struct Node *root)
{
    if (root != NULL)
    {
        postorder(root->left);
        postorder(root->right);
        printf("%d ", root->data);
    }
}


struct Node* search(struct Node *root, int key)
{
    if (root == NULL || root->data == key)
        return root;

    if (key < root->data)
        return search(root->left, key);

    return search(root->right, key);
}


struct Node* findMin(struct Node *root)
{
    struct Node *current;

    current = root;

    while (current != NULL && current->left != NULL)
        current = current->left;

    return current;
}


struct Node* deleteNode(struct Node *root, int key)
{
    struct Node *temp;

    if (root == NULL)
        return root;

    if (key < root->data)
    {
        root->left = deleteNode(root->left, key);
    }

  
    else if (key > root->data)
    {
        root->right = deleteNode(root->right, key);
    }

   
    else
    {
      
        if (root->left == NULL && root->right == NULL)
        {
            free(root);
            return NULL;
        }

    
        else if (root->left == NULL)
        {
            temp = root->right;
            free(root);
            return temp;
        }


        else if (root->right == NULL)
        {
            temp = root->left;
            free(root);
            return temp;
        }

  
        else
        {
            temp = findMin(root->right);

            root->data = temp->data;

            root->right = deleteNode(root->right, temp->data);
        }
    }

    return root;
}

int main()
{
    struct Node *root = NULL;

    int n;
    int value;
    int i;
    int searchValue;

  
    printf("Enter number of inputs: ");
    scanf("%d", &n);

  
    printf("Enter %d values:\n", n);

    for (i = 0; i < n; i++)
    {
        scanf("%d", &value);
        root = insert(root, value);
    }

    
    printf("\nInorder Traversal: ");
    inorder(root);

    printf("\nPreorder Traversal: ");
    preorder(root);

    printf("\nPostorder Traversal: ");
    postorder(root);

  
    printf("\n\nEnter value to search: ");
    scanf("%d", &searchValue);

    if (search(root, searchValue) != NULL)
        printf("Search Result: %d is FOUND.\n", searchValue);
    else
        printf("Search Result: %d is NOT FOUND.\n", searchValue);

 
    root = deleteNode(root, 10);

    printf("\nAfter deleting leaf node 10:");
    printf("\nInorder: ");
    inorder(root);


    root = deleteNode(root, 20);

    printf("\n\nAfter deleting node 20 (one child):");
    printf("\nInorder: ");
    inorder(root);


    root = deleteNode(root, 50);

    printf("\n\nAfter deleting node 50 (two children):");
    printf("\nInorder: ");
    inorder(root);

    printf("\n");

    return 0;
}