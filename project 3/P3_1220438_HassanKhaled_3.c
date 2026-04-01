#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#define MaxEnglishWordSize 50

typedef struct AVLnode *AVLNode;
//this two int for hash size and number of element
int numberOfElement = 0 ;
int hashSize = 0 ;

// this to create avl tree node
struct AVLnode {
    char word[MaxEnglishWordSize];
    int Frequency;
    AVLNode Left;
    AVLNode Right;
    int Height;
};

// this for create hash table node
struct hashVal {
    char word[MaxEnglishWordSize];
    int Frequency;
};


// this code is use to create avl tree and also to make it empty
AVLNode MakeEmpty(AVLNode T) {
    if (T != NULL) {
        MakeEmpty(T->Left);
        MakeEmpty(T->Right);
        free(T);
    }
    return NULL;
}

// this code is used to search for a word in tree
AVLNode Find(char str[], AVLNode T) {
    if (T == NULL)
        return NULL;
    if (stricmp(str, T->word) < 0)
        return Find(str, T->Left);
    else if (stricmp(str, T->word) > 0)
        return Find(str, T->Right);
    else
        return T;
}

// this code is used to search for a minimum word in tree
AVLNode FindMin(AVLNode T) {
    if (T == NULL)
        return NULL;
    else if (T->Left == NULL)
        return T;
    else
        return FindMin(T->Left);
}

// this code is used to search for maximum word in tree
AVLNode FindMax(AVLNode T) {
    if (T != NULL)
        while (T->Right != NULL)
            T = T->Right;

    return T;
}

// this code is used to find a height of any node
int Height(AVLNode P) {
    if (P == NULL)
        return -1;
    else
        return P->Height;
}

// this code to give you max between two integer
int Max(int Lhs, int Rhs) {
    return Lhs > Rhs ? Lhs : Rhs;
}

// this code to do the left rotate
AVLNode SingleRotateWithLeft(AVLNode K2) {
    AVLNode K1;

    K1 = K2->Left;
    K2->Left = K1->Right;
    K1->Right = K2;

    K2->Height = Max(Height(K2->Left), Height(K2->Right)) + 1;
    K1->Height = Max(Height(K1->Left), K2->Height) + 1;

    return K1;
}

// this code to do the right rotate
AVLNode SingleRotateWithRight(AVLNode K1) {
    AVLNode K2;

    K2 = K1->Right;
    K1->Right = K2->Left;
    K2->Left = K1;

    K1->Height = Max(Height(K1->Left), Height(K1->Right)) + 1;
    K2->Height = Max(Height(K2->Right), K1->Height) + 1;

    return K2;  /* New root */
}

// this code to do the right left rotate
AVLNode DoubleRotateWithLeft(AVLNode K3) {
    /* Rotate between K1 and K2 */
    K3->Left = SingleRotateWithRight(K3->Left);

    /* Rotate between K3 and K2 */
    return SingleRotateWithLeft(K3);
}

// this code to do the left right rotate
AVLNode DoubleRotateWithRight(AVLNode K1) {
    /* Rotate between K3 and K2 */
    K1->Right = SingleRotateWithLeft(K1->Right);

    /* Rotate between K1 and K2 */
    return SingleRotateWithRight(K1);
}

// this code to return the tree to the balance state (height.left - height.right = 1 or 0 or -1 )
AVLNode reBalance (AVLNode T){
    // calculate the height of new root
    T->Height = Max(Height(T->Left), Height(T->Right)) + 1;

    // determine where to balance if 2 from left
    if (Height(T->Left) - Height(T->Right) == 2) {
        if (Height(T->Left->Left) >= Height(T->Left->Right))
            T = SingleRotateWithLeft(T);
        else
            T = DoubleRotateWithLeft(T);
    // else if -2 do the balance from right
    } else if (Height(T->Right) - Height(T->Left) == 2) {
        if (Height(T->Right->Right) >= Height(T->Right->Left))
            T = SingleRotateWithRight(T);
        else
            T = DoubleRotateWithRight(T);
    }
    return T ;
}

// this code to insert value to avl tree
AVLNode Insert(char X[], AVLNode T) {
    if (T == NULL) {
        /* Create and return a one-node tree */
        T = malloc(sizeof(struct AVLnode));
        if (T == NULL)
            printf("Out of space!!!");
        else {
            strcpy(T->word, X);
            T->Height = 0;
            T->Left = T->Right = NULL;
            T->Frequency = 1;
        }
    } else if (stricmp(X, T->word) < 0) {
        T->Left = Insert(X, T->Left);
    } else if (stricmp(X, T->word) > 0) {
        T->Right = Insert(X, T->Right);
    } else if (stricmp(X, T->word) == 0) {
        T->Frequency++;
    }
    return reBalance(T);
}

//this code to print the avl tree in order
void PrintInOrder(AVLNode t) {
    if (t != NULL) {
        PrintInOrder(t->Left);
        printf("%s , f = %d , Height = %d , BF = %d\n", t->word, t->Frequency, Height(t), Height(t->Left)- Height(t->Right));
        PrintInOrder(t->Right);
    }
}

//this code to delete an element from avl tree
AVLNode Delete(char X[], AVLNode T) {
    AVLNode TmpCell;

    if (T == NULL) {
        printf("Element not found\n");
        return T;
    }

    if (stricmp(X, T->word) < 0) {
        T->Left = Delete(X, T->Left);
    } else if (stricmp(X, T->word) > 0) {
        T->Right = Delete(X, T->Right);
    } else {
        if (T->Left && T->Right) {
            TmpCell = FindMin(T->Right);
            strcpy(T->word, TmpCell->word);
            T->Frequency = TmpCell->Frequency;
            T->Right = Delete(T->word, T->Right);
        } else {
            TmpCell = T;
            if (T->Left == NULL)
                T = T->Right;
            else if (T->Right == NULL)
                T = T->Left;
            free(TmpCell);
        }
    }

    if (T == NULL)
        return T;

    return reBalance(T);
}

// this code detrmine the number of char in file to make it data size
int fileSize() {
    FILE *file;
    file = fopen("input.txt", "r");
    int count = 0;
    char temp;
    while (fscanf(file, "%c", &temp) != EOF) {
        count++;
    }
    fclose(file);
    return count;
}

// this code to creat the data array that we will load the file on it
char *creatArray() {
    int size = fileSize();
    char *Data = (char *) malloc(size);
    Data[size - 1] = '\0';
    return Data;
}

// this code to load the data from file to the system (array Data)
char *loadInputFile(char *Data) {
    FILE *file;
    file = fopen("input.txt", "r");
    char temp;
    int i = 0;
    while ((temp = fgetc(file)) != EOF) {
        if (temp >= 'a' && temp <= 'z' || temp >= 'A' && temp <= 'Z' || temp == ' ') {
            Data[i] = temp;
            i++;
        }
    }
    Data[i] = '\0';
    fclose(file);
    return Data;
}

// this code to fill up the avl tree with file data
AVLNode createAVL(AVLNode T, char *Data) {
    char *ptr = strtok(Data, " ");
    while (ptr != NULL) {
        T = Insert(ptr, T);
        ptr = strtok(NULL, " ");
    }
    return T;
}

// this code to create array of pointer to struct hashVal
struct hashVal * buildHashTable (struct hashVal * table,int size){
    table = (struct hashVal *)malloc(sizeof (struct hashVal*)*size);
    if (table == NULL)
        printf("no memory");
    else
        return table ;
}

// this code to do the hash process
int hash(char* key, int TableSize) {
   for (int i = 0 ; i < strlen(key);i++){
       key[i] = tolower(key[i]);
   }
    int hashValue = 0;
    while (*key != '\0') {
        hashValue = (hashValue << 5) + *key++;
    }
    if (hashValue < 0 ){
        hashValue = hashValue*-1;
    }
    return hashValue % TableSize;
}

// this code to initialize the hash table with the value null
void initHashTable (struct hashVal * table[] , int size) {
    for (int i = 0 ; i < size ; i ++ ){
        table[i] = NULL ;
    }
}

// this code to print the hash table
void printTable (struct hashVal * table[] , int size){
    printf("\n\n The table data is :\n");
    for (int i = 0 ; i < size ; i++ )
    {
     if (table [i] == NULL){
         printf("%d_---",i);
     }
     else{
         printf("%d_%s , f = %d",i,table[i]->word, table[i]->Frequency);
     }
        printf("\n");
    }
}

//this code to search for value in hash table
struct hashVal * searchInTable (char word[],struct hashVal * table [], int size) {
int index = hash (word,size);
    for (int i = 0 ; i < size ; i ++)
    {
        int try = ((i*i) + index)%size ;
        if (table[try] != NULL && stricmp(table[try]->word,word) == 0 ){
            return table [try];
        }
    }
    return NULL ;
}

// this code to insert a value to hash table
void insertToTable (char word [] , int freq ,struct hashVal * table [] , int size){
    int index = hash(word,size);
    struct hashVal * temp  = searchInTable(word,table,size);
    if (temp == NULL){
        for (int i = 0; i < size; i++) {
            int try = ((i*i) + index) % size;
            if (table[try] == NULL) {
                struct hashVal *newNode = (struct hashVal *) malloc(sizeof(struct hashVal));
                strcpy(newNode->word, word);
                newNode->Frequency = freq;
                table[try] = newNode;
                numberOfElement++ ;
                break ;
            }
        }
    }
    else {
      temp->Frequency ++ ;
    }
}

// this code to determine if the number is prime or not
int isPrime (int value){
    for (int i = 2 ; i < value ; i ++ ){
        if (value % i == 0){
            return 0 ;
        }
    }
    return 1 ;
}

// this code here to detrmine the hash table size
void hashSizeCalc (AVLNode T){
    if (T != NULL) {
        hashSizeCalc(T->Left);
        hashSize ++;
        hashSizeCalc(T->Right);
    }
}

//this code to make the rehash process (make the hash size larger)
struct hashVal *  reHash (struct hashVal * table [] , int size){
    // make a coby from the Present table
    struct hashVal * copy [size];
    initHashTable(copy,size);
    for (int i =0 ; i < size ; i++){
        if (table[i] != NULL) {
            copy[i] = table[i];
        }
    }
    // calculate new size
    int newSize = 2*size ;
    while (isPrime(newSize) != 1){
        newSize ++ ;
    }
    // make the new table
    numberOfElement = 0 ;
    table = (struct hashVal*)realloc(table,sizeof(struct hashVal)*newSize);
    initHashTable(table,newSize);
    // fill the new table with the values we saved in present table
    for (int i = 0 ; i < size ; i ++ ){
        if (copy [i] != NULL){
            insertToTable(copy[i]->word,copy[i]->Frequency,table,newSize);
        }
    }
    // change the size to new size
    hashSize = newSize;
    return table;
}

// this code to delete a value from hash table
void delFromTable (char word [] , int freq ,struct hashVal * table [], int size){
    int index = hash(word,size);
    struct hashVal * temp  = searchInTable(word,table,size);
    if (temp != NULL){
        for (int i = 0; i < size; i++) {
            int try = ((i*i) + index) % size;
            if (table[try] != NULL && stricmp(table[try]->word,word) == 0 ) {
                    free (table[try]);
                    table[try]= NULL ;
                    printf("\n\nThe world (%s) has been deleted\n",word);
                    numberOfElement-- ;
                    break ;
            }
        }
    }
    else {
        printf("\n\nThe word is not exist is the hash table\n");
    }
}

// this code to fill up the hash table with the data in avl tree
void createHash( struct hashVal * HashTable[], AVLNode T, int hashSize) {
    if (T != NULL) {
        createHash(HashTable, T->Left, hashSize);
        insertToTable(T->word,T->Frequency,HashTable,hashSize);
        createHash(HashTable, T->Right, hashSize);
    }
}

//this code to do some statistics calculation on the data in the hash table
void statCalcultion (struct hashVal * table[],int size,AVLNode T){
    int count = 0 , max = 0 , flag = 0;
    char mostfrequent [MaxEnglishWordSize];
    for (int i = 0 ; i < size ; i++){
        if (table[i] != NULL) {
            if (table[i]->Frequency == 1) {
                count++;
            }
            if (table[i]->Frequency > max) {
                max = table[i]->Frequency;
                strcpy(mostfrequent, table[i]->word);
            }
        }
    }
    printf("\n\nWords statistics:");
    printf("\nTotal number of unique word is : %d",count);
    printf("\nThe most frequent word is (%s) with frequency : %d",mostfrequent,max);
    AVLNode temp ;
    printf("\nThe lest of word repeated in hash table more than specific threshold in the tree:\n");
    for (int i = 0 ; i < size ; i++){
        if (table[i] != NULL){
            temp = Find(table[i]->word,T);
            if (temp != NULL){
                if (table[i]->Frequency > temp->Frequency){
                        printf(" The word (%s),in hash table (f = %d),in tree (f = %d)\n",table[i]->word,table[i]->Frequency,T->Frequency) ;
                        flag = 1 ;
                }
            }
        }
    }
    if (flag != 1){
        printf("Their is no word repeated repeated in hash table more than specific threshold in the tree\n");
    }

    int number , flag2 = 0 ;
    printf("Enter the number of frequency to compare with : ");
    scanf("%d",&number);
    printf("The lest of word repeated in hash table more than %d:\n",number);
    for (int i = 0 ; i < size ; i++){
        if (table[i] != NULL){
            if (table [i]->Frequency > number){
                printf(" The word (%s),in hash table (f = %d),\n",table[i]->word,table[i]->Frequency) ;
                flag2 = 1 ;
            }
        }
    }
    if (flag2 != 1){
        printf("Their is no word repeated in hash table more than %d\n",number);
    }
}

int main() {
    AVLNode tree = NULL;
    char *Data = creatArray();
    // this flags to make me know if i do this case before or not
    int op = 0, flag = 0, flag2 = 0 ;
    struct hashVal * HashTable ;
    while (op != 11) {
        printf("\n///////////////////////////Main Menu///////////////////////////");
        printf("\n1. Load data from the file. \n2. Create the AVL tree. \n3. Insert a word to the AVL tree. \n4. Delete a word from the AVL tree. \n5. Print the words as sorted in the AVL tree. \n6. Create the Hash Table. \n7. Insert a word to the Hash table. \n8. Delete a word from the hash table. \n9. Search for a word in the hash table and print its frequency. \n10. Print words statistics. \n11. Exit the application.\n");
        printf("\nSelect an operation : ");
        scanf("%d", &op);
        printf("\n///////////////////////////////////////////////////////////////");
        switch (op) {
            case 1 :
                if (flag == 0) {
                    Data = loadInputFile(Data);
                    printf("\n\nThe text has been loaded\n");
                    printf("%s", Data);
                    flag = 1;
                } else {
                    printf("\n\nThe text is already loaded\n");
                }
                break;
            case 2 :
                if (flag == 1) {
                    tree = MakeEmpty(tree);
                    tree = createAVL(tree, Data);
                    printf("\n\nThe tree has been created and filled up with the text\n");
                    flag = 2;
                } else if (flag == 2) {
                    printf("\n\nThe tree has been created already\n");
                } else {
                    printf("\n\nload the text from file first !!!\n");
                }
                break;
            case 3 :
                if (flag == 2) {
                    char temp[MaxEnglishWordSize];
                    printf("\n\nEnter the world you want to insert to tree:");
                    scanf("%s", temp);
                    tree = Insert(temp, tree);
                    printf("\nThe world (%s) has inserted successfully\n", temp);
                } else {
                    printf("\n\ncreate AVL tree first !!!!\n");
                }
                break;
            case 4 :
                if (flag == 2) {
                    char temp[MaxEnglishWordSize];
                    printf("\n\nEnter the world you want to remove from tree:");
                    scanf("%s", temp);
                   AVLNode temp2 = Find(temp,tree);
                    tree = Delete(temp, tree);
                    if (temp2 != NULL) {
                        printf("\nThe world (%s) has removed successfully\n", temp);
                    }

                } else {
                    printf("\n\ncreate AVL tree first !!!!\n");
                }

                break;
            case 5 :
                if (flag == 2) {
                    printf("\n\n AVL tree (InOrder) :\n");
                    PrintInOrder(tree);
                    printf("\n");
                } else {
                    printf("\n\ncreate AVL tree first !!!!\n");
                }
                break;
            case 6 :
                if (flag2 == 0 && flag == 2) {
                    hashSizeCalc(tree);
                    HashTable = buildHashTable(HashTable,hashSize);
                    initHashTable(HashTable,hashSize);
                    createHash(HashTable,tree,hashSize);
                    HashTable = reHash(HashTable,hashSize);
                    printf("\n\nHash Table has been created filled up with the text\n");
                    printTable(HashTable,hashSize);
                    flag2 = 1 ;
                }
                else if (flag2 == 1) {
                    printf("\n\nThe hash table is created already\n");
                }
                else{
                    printf("\n\ncreate AVL tree first !!!\n");
                }
                break;
            case 7 :
                if (flag2 == 1) {
                    char temp [MaxEnglishWordSize];
                    printf("\n\nEnter the word :");
                    scanf("%s",temp);
                    if (numberOfElement >= floor(0.6*hashSize)){
                        HashTable = reHash(HashTable,hashSize);
                    }
                    insertToTable(temp,1,HashTable,hashSize);
                    printf("\nThe world (%s) has inserted successfully\n", temp);
                    printTable(HashTable,hashSize);
                }
                else{
                    printf("\n\ncreate hash table first !!!\n");
                }
                break;
            case 8 :
                if (flag2 == 1) {
                    char temp [MaxEnglishWordSize];
                    printf("\n\nEnter the word :");
                    scanf("%s",temp);
                    delFromTable(temp,1,HashTable,hashSize);
                    printTable(HashTable,hashSize);
                }
                else{
                    printf("\n\ncreate hash table first !!!\n");
                }
                break;
            case 9 :
                if (flag2 == 1) {
                    char temp [MaxEnglishWordSize];
                    printf("\n\nEnter the word :");
                    scanf("%s",temp);
                    struct hashVal *ptr = searchInTable(temp , HashTable, hashSize);
                    if (ptr != NULL){
                        printf("\nThe word (%s) is found at and it frequency is : %d\n",temp,ptr->Frequency);
                    }
                    else{
                        printf ("The word (%s) is not exist in hash table",temp);
                    }
                }
                else{
                    printf("\n\ncreate hash table first !!!\n");
                }
                break;
            case 10 :
                if (flag2 == 1) {
                     statCalcultion(HashTable,hashSize,tree);
                }
                else{
                    printf("\n\ncreate hash table first !!!\n");
                }
                break;
            case 11 :printf("\n\nloading ......\nThanks for using program\nGoodBye!\n");
                break;
            default:
                printf("\n\nPlease try again\n");
                printf("Please enter a number from 1 to 11 relative to the number of existing transactions\n\n");
                break;
        }
    }
    free(Data);
    return 0;
}