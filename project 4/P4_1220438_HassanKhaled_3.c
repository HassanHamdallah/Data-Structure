#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MaxEnglishWordSize 50
#define MaxSize 50

typedef struct node_v *Vertex;
typedef struct node_e *Edge;
typedef struct node_v2 *Vertex2;
typedef struct node_e2 *Edge2;
typedef struct node_q *Q;

// this the vertex node for courses
struct node_v {
    char str[MaxEnglishWordSize];
    int indegree;
    Edge next;
    Vertex down;
};

// this the edge node for courses
struct node_e {
    char str[MaxEnglishWordSize];
    Edge next;
};

// this is the vertex node for building
struct node_v2 {
    char str[MaxEnglishWordSize];
    Edge2 next;
    Vertex2 down;
    int isexplored;
};

// this is the edge node for building
struct node_e2 {
    char str[MaxEnglishWordSize];
    Edge2 next;
    int weight;
};

// this is a q node that take a course node
struct node_q {
    Vertex vertex;
    Q next;
    Q rear;
};

// that is a heap node
struct Heap {
    int value;
    char str[MaxSize];
    char path[MaxSize][MaxEnglishWordSize];
    int pathLen;
};

typedef struct Heap *Heap;

// this is the heap array (priority queue)
Heap heap[MaxSize];
int heapSize;


// this function is initialize the heap array
void createHeap() {
    heap[0] = (Heap) malloc(sizeof(struct Heap));
    if (heap[0] == NULL) {
        printf("sorry no memory!\n");
    }
    heap[0]->value = INT_MAX;
    strcpy(heap[0]->str, "");
    heapSize = 0;
}

// this function to give the right son in heap
int right(int val) {
    return (2 * val) + 1;
}

// this function to give the right son in heap
int left(int val) {
    return (2 * val);
}

// this function to give the parent in heap
int parent(int val) {
    return val / 2;
}

// this function is doing the insertion to heap and heapify the heap if needed
void insertToHeap(int val, char str[], char path[][MaxEnglishWordSize], int pathLen) {
    if (heapSize + 1 == MaxSize) {
        printf("The Heap is full\n");
        return;
    }
    heapSize++;
    heap[heapSize] = (Heap) malloc(sizeof(struct Heap));
    if (heap[heapSize] == NULL) {
        printf("sorry no memory!\n");
    }
    heap[heapSize]->value = val;
    strcpy(heap[heapSize]->str, str);
    heap[heapSize]->pathLen = pathLen;
    for (int i = 0; i < pathLen; i++) {
        strcpy(heap[heapSize]->path[i], path[i]);
    }
    strcpy(heap[heapSize]->path[pathLen], str);
    heap[heapSize]->pathLen++;

    int tocompare = heapSize;
    while (tocompare > 1 && heap[parent(tocompare)]->value > heap[tocompare]->value) {
        Heap temp = heap[parent(tocompare)];
        heap[parent(tocompare)] = heap[tocompare];
        heap[tocompare] = temp;

        tocompare = parent(tocompare);
    }
}

// this function is give the root of heap (min value) and heapify the heap if needed
Heap dequeueMin() {
    if (heapSize == 0) {
        printf("The Heap is empty\n");
        return NULL;
    }

    Heap minNode = heap[1];
    heap[1] = heap[heapSize];
    heapSize--;
    int index = 1;
    while (1) {
        int leftChild = left(index);
        int rightChild = right(index);
        int smallest = index;
        if (leftChild <= heapSize && heap[leftChild]->value < heap[smallest]->value) {
            smallest = leftChild;
        }
        if (rightChild <= heapSize && heap[rightChild]->value < heap[smallest]->value) {
            smallest = rightChild;
        }
        if (smallest != index) {
            Heap temp = heap[index];
            heap[index] = heap[smallest];
            heap[smallest] = temp;
            index = smallest;
        } else {
            break;
        }
    }
    return minNode;
}

// this function to create a queue
Q createQ() {
    Q q = (Q) malloc(sizeof(struct node_q));
    if (q == NULL) {
        printf("sorry no memory!\n");
    }
    q->next = NULL;
    q->rear = NULL;
    return q;
}

// this function to do the enqueue (insert last)
void enQueue(Q q, Vertex vertex) {
    Q newNode = (Q) malloc(sizeof(struct node_q));
    if (newNode == NULL) {
        printf("sorry no memory!\n");
    }
    newNode->vertex = vertex;
    newNode->next = NULL;
    if (q->next == NULL) {
        q->next = newNode;
        q->rear = newNode;
    } else {
        q->rear->next = newNode;
        q->rear = newNode;
    }
}

// this function to do the delete first (deQueue)
void deQueue(Q q) {
    if (q->next != NULL) {
        Q temp = q->next;
        q->next = q->next->next;
        free(temp);
        if (q->next == NULL) {
            q->rear = NULL;
        }
    }
}

// this function to create a vertex list for courses
Vertex createVertexlist() {
    Vertex Head = (Vertex) malloc(sizeof(struct node_v));
    if (Head == NULL) {
        printf("Vertex list memory allocation failed!\n");
    }
    Head->down = NULL;
    return Head;
}

// this function to create a edge list for courses
Edge createEdgelist() {
    Edge Head = (Edge) malloc(sizeof(struct node_e));
    if (Head == NULL) {
        printf("Edge list memory allocation failed!\n");
    }
    Head->next = NULL;
    return Head;
}

// this function to insert last a course  to vertex list
Vertex insertVertex(char name[], Vertex head) {
    Vertex vertex = (Vertex) malloc(sizeof(struct node_v));
    if (vertex == NULL) {
        printf("Vertex memory allocation failed!\n");
    }
    Vertex temp = head;
    while (temp->down != NULL) {
        temp = temp->down;
    }
    temp->down = vertex;
    vertex->down = NULL;
    strcpy(vertex->str, name);
    Edge edgeHead = createEdgelist();
    vertex->next = edgeHead;
    vertex->indegree = 0;
    return vertex;
}

// this function to insert last a course  to edge list
Edge insertEdge(char name[], Edge head) {
    Edge edge = (Edge) malloc(sizeof(struct node_e));
    if (edge == NULL) {
        printf("Edge memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }
    Edge temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = edge;
    edge->next = NULL;
    strcpy(edge->str, name);
    return edge;
}

// this function to delete edge list
void deleteEdgelist(Edge head) {
    Edge current = head->next;
    Edge next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    head->next = NULL;
}

// this function to delete specific course from vertex list
Vertex deleteVertex(Vertex head, char name[]) {
    Vertex temp = head;
    while (temp != NULL && temp->down != NULL) {
        if (!strcmp(temp->down->str, name)) {
            break;
        }
        temp = temp->down;
    }
    if (temp != NULL && temp->down != NULL) {
        Vertex ptr = temp->down;
        temp->down = ptr->down;
        deleteEdgelist(ptr->next);
        free(ptr);
    }

    return head;
}

// this function search and return a course from vertex list
Vertex findVertex(char name[], Vertex mainHead) {
    Vertex temp = mainHead->down;
    while (temp != NULL) {
        if (!strcmp(temp->str, name)) {
            return temp;
        }
        temp = temp->down;
    }
    return NULL;
}

// this function to create a vertex list for buildings
Vertex2 createVertexlist2() {
    Vertex2 Head = (Vertex2) malloc(sizeof(struct node_v2));
    if (Head == NULL) {
        printf("Vertex list memory allocation failed!\n");
    }
    Head->down = NULL;
    return Head;
}

// this function to create an edge list for buildings
Edge2 createEdgelist2() {
    Edge2 Head = (Edge2) malloc(sizeof(struct node_e2));
    if (Head == NULL) {
        printf("Edge list memory allocation failed!\n");
    }
    Head->next = NULL;
    return Head;
}

// this function to insert last a build to vertex list
Vertex2 insertVertex2(char name[], Vertex2 head) {
    Vertex2 vertex = (Vertex2) malloc(sizeof(struct node_v2));
    if (vertex == NULL) {
        printf("Vertex memory allocation failed!\n");
    }
    Vertex2 temp = head;
    while (temp->down != NULL) {
        temp = temp->down;
    }
    temp->down = vertex;
    vertex->down = NULL;
    strcpy(vertex->str, name);
    Edge2 edgeHead = createEdgelist2();
    vertex->next = edgeHead;
    vertex->isexplored = 0;
    return vertex;
}

// this function to insert last a build to edge list
Edge2 insertEdge2(char name[], Edge2 head, int weight) {
    Edge2 edge = (Edge2) malloc(sizeof(struct node_e2));
    if (edge == NULL) {
        printf("Edge memory allocation failed!\n");
    }
    Edge2 temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = edge;
    edge->next = NULL;
    strcpy(edge->str, name);
    edge->weight = weight;
    return edge;
}

// this function search and return a build from vertex list
Vertex2 findVertex2(char name[], Vertex2 mainHead) {
    Vertex2 temp = mainHead->down;
    while (temp != NULL) {
        if (!strcmp(temp->str, name)) {
            return temp;
        }
        temp = temp->down;
    }
    return NULL;
}

// this function to load building file to lists
void loadBuildingFile(Vertex2 mainHead) {
    char line[MaxEnglishWordSize * 3];
    char split[3][MaxEnglishWordSize];
    Vertex2 v1, v2;
    FILE *file;
    file = fopen("input_buildings.txt", "r");
    if (file == NULL) {
        printf("Could not open input_buildings.txt\n");
    }
    while (fgets(line, MaxEnglishWordSize, file) != NULL) {
        int size = strlen(line);
        if (line[size - 1] == '\n') {
            line[size - 1] = '\0';
        }
        char *ptr = strtok(line, "#");
        int i = 0;
        while (ptr != NULL) {
            strcpy(split[i], ptr);
            ptr = strtok(NULL, "#");
            i++;
        }
        v1 = findVertex2(split[0], mainHead);
        if (v1 == NULL) {
            insertVertex2(split[0], mainHead);
        }
        v1 = findVertex2(split[1], mainHead);
        if (v1 == NULL) {
            insertVertex2(split[1], mainHead);
        }
    }
    fclose(file);
    file = fopen("input_buildings.txt", "r");
    if (file == NULL) {
        printf("Could not open input_buildings.txt\n");
    }
    while (fgets(line, MaxEnglishWordSize, file) != NULL) {
        int size = strlen(line);
        if (line[size - 1] == '\n') {
            line[size - 1] = '\0';
        }
        char *ptr = strtok(line, "#");
        int i = 0;
        while (ptr != NULL) {
            strcpy(split[i], ptr);
            ptr = strtok(NULL, "#");
            i++;
        }
        v1 = findVertex2(split[0], mainHead);
        insertEdge2(split[1], v1->next, atoi(split[2]));
    }
    fclose(file);
}

// this function to load courses file to lists
void loadCourseFile(Vertex mainHead) {
    char line[MaxEnglishWordSize * 3];
    char courses[3][MaxEnglishWordSize];
    Vertex v1, v2;
    FILE *file;
    file = fopen("input_courses.txt", "r");
    if (file == NULL) {
        printf("Could not open input_courses.txt\n");
    }
    while (fgets(line, MaxEnglishWordSize, file) != NULL) {
        int size = strlen(line);
        if (line[size - 1] == '\n') {
            line[size - 1] = '\0';
        }
        char *ptr = strtok(line, "#");
        int i = 0;
        while (ptr != NULL) {
            strcpy(courses[i], ptr);
            ptr = strtok(NULL, "#");
            i++;
        }
        v1 = findVertex(courses[0], mainHead);
        if (v1 == NULL) {
            insertVertex(courses[0], mainHead);
        }
        v1 = findVertex(courses[1], mainHead);
        if (v1 == NULL) {
            insertVertex(courses[1], mainHead);
        }
        v1 = findVertex(courses[2], mainHead);
        if (v1 == NULL && i == 3) {
            insertVertex(courses[2], mainHead);
        }
    }
    fclose(file);
    file = fopen("input_courses.txt", "r");
    if (file == NULL) {
        printf("Could not open input_courses.txt\n");
    }
    while (fgets(line, MaxEnglishWordSize, file) != NULL) {
        int size = strlen(line);
        if (line[size - 1] == '\n') {
            line[size - 1] = '\0';
        }
        char *ptr = strtok(line, "#");
        int i = 0;
        while (ptr != NULL) {
            strcpy(courses[i], ptr);
            ptr = strtok(NULL, "#");
            i++;
        }
        v1 = findVertex(courses[1], mainHead);
        if (i == 3) {
            v2 = findVertex(courses[2], mainHead);
            insertEdge(courses[0], v2->next);
            v2 = findVertex(courses[0], mainHead);
            v2->indegree++;
        }
        insertEdge(courses[0], v1->next);
        v1 = findVertex(courses[0], mainHead);
        v1->indegree++;
    }
    fclose(file);
}

// this function to implement the topological sort algorithm
Vertex topologicalSort(Vertex head) {
    Q q = createQ();
    Vertex sortedGraph = createVertexlist();
    Vertex temp = head->down;
    while (temp != NULL) {
        if (temp->indegree == 0) {
            enQueue(q, temp);
        }
        temp = temp->down;
    }
    while (q->next != NULL) {
        Vertex current = q->next->vertex;
        deQueue(q);
        insertVertex(current->str, sortedGraph);
        Edge edge = current->next->next;
        while (edge != NULL) {
            Vertex adjVertex = findVertex(edge->str, head);
            adjVertex->indegree--;
            if (adjVertex->indegree == 0) {
                enQueue(q, adjVertex);
            }
            edge = edge->next;
        }
        head = deleteVertex(head, current->str);
    }
    return sortedGraph;
}

// this function to do option number 5
void printTopologicalSort(Vertex mainHead) {
    printf("\n");
    for (Vertex i = mainHead->down; i != NULL; i = i->down) {
        printf("%s\n", i->str);
    }
}

// this function make all buildings vertex list (isexplored = 0)
void isexploredinitializar(Vertex2 mainHead) {
    Vertex2 temp = mainHead->down;
    while (temp != NULL) {
        temp->isexplored = 0;
        temp = temp->down;
    }
}

// this function to do the option number 2 using dijkstra algorithm (using heap)
int Distdijkstra(Vertex2 mainHead, char src[], char dis[]) {
    createHeap();
    insertToHeap(0, src, NULL, 0);
    int minDist = 0;
    while (heapSize != 0) {
        Heap toExplore = dequeueMin();
        if (!(strcmp(toExplore->str, dis))) {
            minDist = toExplore->value;
            break;
        }
        Vertex2 graphVertex = findVertex2(toExplore->str, mainHead);
        Edge2 edgeHead = graphVertex->next;
        Edge2 temp = edgeHead->next;
        if (graphVertex->isexplored != 1) {
            while (temp != NULL) {
                insertToHeap((temp->weight + toExplore->value), temp->str, toExplore->path, toExplore->pathLen);
                temp = temp->next;
            }
            graphVertex->isexplored = 1;
        }
    }
    isexploredinitializar(mainHead);
    return minDist;
}

// this function to do the option number 3 using dijkstra algorithm (using heap)
void pathDijkstra(Vertex2 mainHead, char src[], char dis[]) {
    createHeap();
    insertToHeap(0, src, NULL, 0);
    while (heapSize != 0) {
        Heap toExplore = dequeueMin();
        if (!(strcmp(toExplore->str, dis))) {
            printf("\nThe shortest path from %s to %s is:\n", src, dis);
            for (int i = 0; i < toExplore->pathLen; i++) {
                printf("%s ", toExplore->path[i]);
            }
            printf("\nTotal distance: %d\n", toExplore->value);
            return;
        }
        Vertex2 graphVertex = findVertex2(toExplore->str, mainHead);
        Edge2 edgeHead = graphVertex->next;
        Edge2 temp = edgeHead->next;
        if (graphVertex->isexplored != 1) {
            while (temp != NULL) {
                insertToHeap((temp->weight + toExplore->value), temp->str, toExplore->path, toExplore->pathLen);
                temp = temp->next;
            }
            graphVertex->isexplored = 1;
        }
    }
    printf("There is no path between %s and %s\n", src, dis);
}

int main() {
    Vertex vertexHead = createVertexlist();
    Vertex2 vertexHead2 = createVertexlist2();
    int op = 0, flag = 0, flag2 = 0;
    while (op != 6) {
        printf("\n///////////////////////////Main Menu///////////////////////////\n");
        printf("1. Load the two files.\n2. Calculate the shortest distance between two buildings.\n3. Print the shortest route between two buildings and the total distance.\n4. Sort the courses using the topological sort.\n5. Print the sorted courses.\n6. Exit the application.\n\nEnter your operation: ");
        scanf("%d", &op);
        printf("\n///////////////////////////////////////////////////////////////");
        switch (op) {
            case 1:
                if (flag == 0) {
                    loadCourseFile(vertexHead);
                    loadBuildingFile(vertexHead2);
                    printf("\n\nThe Files are loaded Successfully\n");
                    flag = 1;
                } else {
                    printf("\n\nThe Files are already loaded\n");
                }
                break;
            case 2: {
                if (flag == 1) {
                    char dis[MaxEnglishWordSize], src[MaxEnglishWordSize];
                    printf("\n\nEnter the start build :");
                    scanf("%s", src);
                    if (findVertex2(src, vertexHead2) == NULL) {
                        printf("\n%s is not in the graph!!!\n", src);
                        break;
                    }
                    printf("\nEnter the end build : ");
                    scanf("%s", dis);
                    if (findVertex2(dis, vertexHead2) == NULL) {
                        printf("\n%s is not in the graph!!!\n", dis);
                        break;
                    }
                    if (!strcmp(dis, src)) {
                        printf("\ncome on man you are in the building already\n");
                        break;
                    }
                    int distance = Distdijkstra(vertexHead2, src, dis);
                    if (distance == 0) {
                        printf("\nThere is no path between %s and %s\n", src, dis);
                        break;
                    } else {
                        printf("\nThe distance between %s and %s is %d\n", src, dis, distance);
                        break;

                    }
                } else {
                    printf("\n\nLoad the files first !!!!!\n");
                    break;
                }
            }
            case 3: {
                if (flag == 1) {
                    char dis[MaxEnglishWordSize], src[MaxEnglishWordSize];
                    printf("\n\nEnter the start build :");
                    scanf("%s", src);
                    if (findVertex2(src, vertexHead2) == NULL) {
                        printf("\n%s is not in the graph!!!\n", src);
                        break;
                    }
                    printf("\nEnter the end build : ");
                    scanf("%s", dis);
                    if (findVertex2(dis, vertexHead2) == NULL) {
                        printf("\n%s is not in the graph!!!\n", dis);
                        break;
                    }
                    if (!strcmp(dis, src)) {
                        printf("\ncome on man you are in the building already\n");
                        break;
                    }
                    pathDijkstra(vertexHead2, src, dis);
                    isexploredinitializar(vertexHead2);
                    break;
                } else {
                    printf("\n\nLoad the files first !!!!!\n");
                    break;
                }
            }
            case 4:
                if (flag == 1 && flag2 == 0) {
                    vertexHead = topologicalSort(vertexHead);
                    printf("\n\nThe courses is now sorted using topological sort\n");
                    flag2 = 1;
                    break;

                } else {
                    printf("\n\nLoad the files first !!!!!\n");
                    break;
                }
            case 5:
                if (flag == 1 && flag2 == 1) {
                    printTopologicalSort(vertexHead);
                    break;
                } else if (flag == 1 && flag2 == 0) {
                    printf("\n\nSort the courses first !!!!!\n");
                    break;
                } else if (flag == 0) {
                    printf("\n\nLoad the files first !!!!!\n");
                    break;
                }
            case 6:
                printf("\n\nGoodbye!!!\n");
                break;
            default:
                printf("\n\nPlease try again.\n");
                break;
        }
    }
    return 0;
}
