#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct Node {
    int data;
    struct Node *left;
    struct Node *right;
};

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

struct Node* search(struct Node *root, int data)
{
    if (root == NULL || root->data == data)
        return root;

    if (data < root->data)
        return search(root->left, data);

    return search(root->right, data);
}


struct Node* findMin(struct Node *root)
{
    struct Node *current;

    current = root;

    while (current != NULL && current->left != NULL)
        current = current->left;

    return current;
}

struct Node* deleteNode(struct Node *root, int data)
{
    struct Node *temp;

    if (root == NULL)
        return root;

    if (data < root->data)
    {
        root->left = deleteNode(root->left, data);
    }
    else if (data > root->data)
    {
        root->right = deleteNode(root->right, data);
    }
    else
    {

        if (root->left == NULL && root->right == NULL)
        {
            free(root);
            return NULL;
        }


        if (root->left == NULL)
        {
            temp = root->right;
            free(root);
            return temp;
        }

   
        if (root->right == NULL)
        {
            temp = root->left;
            free(root);
            return temp;
        }


        temp = findMin(root->right);
        root->data = temp->data;
        root->right = deleteNode(root->right, temp->data);
    }

    return root;
}


int height(struct Node *root)
{
    int leftHeight;
    int rightHeight;

    if (root == NULL)
        return 0;

    leftHeight = height(root->left);
    rightHeight = height(root->right);

    if (leftHeight > rightHeight)
        return leftHeight + 1;
    else
        return rightHeight + 1;
}


void freeTree(struct Node *root)
{
    if (root != NULL)
    {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}


void generateRandom(int arr[], int n)
{
    int i;
    int j;
    int temp;

    for (i = 0; i < n; i++)
        arr[i] = i + 1;

    /* Shuffle */
    for (i = n - 1; i > 0; i--)
    {
        j = rand() % (i + 1);

        temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}


void generateSorted(int arr[], int n)
{
    int i;

    for (i = 0; i < n; i++)
        arr[i] = i + 1;
}


void generateReverseSorted(int arr[], int n)
{
    int i;

    for (i = 0; i < n; i++)
        arr[i] = n - i;
}


void runExperiment(char type[], int arr[], int n)
{
    struct Node *root;
    clock_t start;
    clock_t end;

    double buildTime;
    double searchTime;
    double deleteTime;

    int i;
    int key;

    root = NULL;

  

    start = clock();

    for (i = 0; i < n; i++)
        root = insert(root, arr[i]);

    end = clock();

    buildTime = (double)(end - start) / CLOCKS_PER_SEC;

  

    int treeHeight = height(root);



    start = clock();

    for (i = 0; i < 1000; i++)
    {

        key = (i % n) + 1;
        search(root, key);
    }

    end = clock();

    searchTime = (double)(end - start) / CLOCKS_PER_SEC;

    

    start = clock();

    for (i = 0; i < 500 && i < n; i++)
    {

        key = i + 1;
        root = deleteNode(root, key);
    }

    end = clock();

    deleteTime = (double)(end - start) / CLOCKS_PER_SEC;

   

    printf("%-15s %-8d %-15.6f %-10d %-15.6f %-15.6f\n",
           type,
           n,
           buildTime,
           treeHeight,
           searchTime,
           deleteTime);

    freeTree(root);
}

int main()
{
    int sizes[] = {1000, 5000, 10000};
    int numberOfSizes = 3;

    int *arr;

    int i;
    int n;

    srand((unsigned int)time(NULL));

    printf("\n");
    printf("===============================================================\n");
    printf("          BST PERFORMANCE ANALYSIS\n");
    printf("===============================================================\n");

    printf("\n%-15s %-8s %-15s %-10s %-15s %-15s\n",
           "Input Type",
           "n",
           "Build Time",
           "Height",
           "1000 Searches",
           "500 Deletes");

    printf("--------------------------------------------------------------------------------\n");

    for (i = 0; i < numberOfSizes; i++)
    {
        n = sizes[i];

        arr = (int*)malloc(n * sizeof(int));

        /* Random */
        generateRandom(arr, n);
        runExperiment("Random", arr, n);

        /* Sorted */
        generateSorted(arr, n);
        runExperiment("Sorted", arr, n);

        /* Reverse sorted */
        generateReverseSorted(arr, n);
        runExperiment("Reverse", arr, n);

        free(arr);
    }

    printf("\n");
    printf("Note: Time values are measured in seconds.\n");

    return 0;
}