#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_V 15
#define INF 99999
#define WALKING_SPEED_MPM 80.0  // Average walking speed: 80 meters/minute

// Structure to represent a campus building/vertex
typedef struct {
    int id;
    char name[40];
    char category[25];
} Location;

// Global Graph Data Structures
Location locations[MAX_V];
int graph[MAX_V][MAX_V];
int numVertices = 0;

// Function Prototypes
void initializeCampusMap();
void displayLocations();
void displayAdjacencyMatrix();
void displayDirectRoads();
int minDistance(int dist[], bool visited[]);
void printPath(int parent[], int j);
void findShortestRoute(int src, int dest);
void findAllRoutesFromSource(int src);
void addNewLocation();
void updateOrBlockRoad();
void searchLocation();
void toLowerCase(char *str);

int main() {
    int choice, src, dest;

    initializeCampusMap();

    while (1) {
        printf("\n====================================================\n");
        printf("       CAMPUS SHORTEST ROUTE FINDER (DSA PROJECT)   \n");
        printf("====================================================\n");
        printf("  1. View All Campus Locations\n");
        printf("  2. View Direct Roads & Distances\n");
        printf("  3. View Adjacency Matrix (graph[V][V])\n");
        printf("  4. Find Shortest Route (Source -> Destination)\n");
        printf("  5. Find Shortest Routes to ALL Buildings\n");
        printf("  6. Add a New Campus Location (Vertex)\n");
        printf("  7. Add / Update / Block a Road (Edge)\n");
        printf("  8. Search Location by Name\n");
        printf("  9. Exit\n");
        printf("----------------------------------------------------\n");
        printf("Enter your choice (1-9): ");
        fflush(stdout);

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n'); // Clear invalid input buffer
            printf("Invalid input! Please enter a number.\n");
            continue;
        }

        switch (choice) {
            case 1:
                displayLocations();
                break;

            case 2:
                displayDirectRoads();
                break;

            case 3:
                displayAdjacencyMatrix();
                break;

            case 4:
                displayLocations();
                printf("\nEnter Starting Location ID (0-%d): ", numVertices - 1);
                fflush(stdout);
                scanf("%d", &src);
                printf("Enter Destination Location ID (0-%d): ", numVertices - 1);
                fflush(stdout);
                scanf("%d", &dest);

                if (src < 0 || src >= numVertices || dest < 0 || dest >= numVertices) {
                    printf("Error: Invalid location ID selected!\n");
                } else if (src == dest) {
                    printf("You are already at %s! Distance: 0 meters.\n", locations[src].name);
                } else {
                    findShortestRoute(src, dest);
                }
                break;

            case 5:
                displayLocations();
                printf("\nEnter Starting Location ID (0-%d): ", numVertices - 1);
                fflush(stdout);
                scanf("%d", &src);
                if (src < 0 || src >= numVertices) {
                    printf("Error: Invalid location ID selected!\n");
                } else {
                    findAllRoutesFromSource(src);
                }
                break;

            case 6:
                addNewLocation();
                break;

            case 7:
                updateOrBlockRoad();
                break;

            case 8:
                searchLocation();
                break;

            case 9:
                printf("Exiting Campus Route Finder. Goodbye!\n");
                return 0;

            default:
                printf("Invalid choice! Please select between 1 and 9.\n");
        }
    }
    return 0;
}

// Pre-loads initial campus vertices and weighted undirected edges
void initializeCampusMap() {
    for (int i = 0; i < MAX_V; i++) {
        for (int j = 0; j < MAX_V; j++) {
            graph[i][j] = 0;
        }
    }

    const char *names[] = {
        "Main Gate", "Admin Block", "Central Library",
        "CSE Department", "College Canteen", "Girls Hostel",
        "Sports Complex", "Auditorium"
    };
    const char *categories[] = {
        "Entrance", "Administration", "Academic",
        "Academic", "Amenities", "Residential",
        "Recreation", "Events"
    };

    numVertices = 8;
    for (int i = 0; i < numVertices; i++) {
        locations[i].id = i;
        strcpy(locations[i].name, names[i]);
        strcpy(locations[i].category, categories[i]);
    }

    // Undirected road connections (distances in meters)
    int roads[][3] = {
        {0, 1, 120}, {0, 4, 250}, {1, 2, 150},
        {1, 3, 200}, {1, 7, 140}, {2, 3, 100},
        {2, 4, 180}, {2, 5, 300}, {3, 5, 220},
        {4, 5, 160}, {4, 6, 190}, {5, 6, 210},
        {6, 7, 260}
    };

    int numRoads = sizeof(roads) / sizeof(roads[0]);
    for (int i = 0; i < numRoads; i++) {
        int u = roads[i][0];
        int v = roads[i][1];
        int w = roads[i][2];
        graph[u][v] = w;
        graph[v][u] = w;
    }
}

// Displays all vertices stored in the locations array
void displayLocations() {
    printf("\n--- CAMPUS LOCATIONS (VERTICES: %d) ---\n", numVertices);
    printf("%-4s | %-20s | %-15s\n", "ID", "Building Name", "Category");
    printf("---------------------------------------------\n");
    for (int i = 0; i < numVertices; i++) {
        printf("%-4d | %-20s | %-15s\n",
               locations[i].id, locations[i].name, locations[i].category);
    }
}

// Displays all active edges in the graph
void displayDirectRoads() {
    int edgeCount = 0;
    printf("\n--- DIRECT CAMPUS ROADS (WEIGHTED EDGES) ---\n");
    for (int i = 0; i < numVertices; i++) {
        for (int j = i + 1; j < numVertices; j++) {
            if (graph[i][j] > 0) {
                printf("%-18s <---> %-18s : %4d m\n",
                       locations[i].name, locations[j].name, graph[i][j]);
                edgeCount++;
            }
        }
    }
    printf("Total Active Roads: %d\n", edgeCount);
}

// Prints the 2D Adjacency Matrix representation
void displayAdjacencyMatrix() {
    printf("\n--- ADJACENCY MATRIX (graph[%d][%d]) ---\n     ", numVertices, numVertices);
    for (int i = 0; i < numVertices; i++) {
        printf("V%-3d ", i);
    }
    printf("\n");
    for (int i = 0; i < numVertices; i++) {
        printf("V%-3d ", i);
        for (int j = 0; j < numVertices; j++) {
            printf("%-4d ", graph[i][j]);
        }
        printf(" (%s)\n", locations[i].name);
    }
}

// Picks the unvisited vertex with the minimum tentative distance
int minDistance(int dist[], bool visited[]) {
    int min = INF, minIndex = -1;
    for (int v = 0; v < numVertices; v++) {
        if (!visited[v] && dist[v] <= min) {
            min = dist[v];
            minIndex = v;
        }
    }
    return minIndex;
}

// Recursively backtracks through parent[] to print the shortest route
void printPath(int parent[], int j) {
    if (parent[j] == -1) {
        printf("%s", locations[j].name);
        return;
    }
    printPath(parent, parent[j]);
    printf(" -> %s", locations[j].name);
}

// Dijkstra's Single-Source Shortest Path Algorithm (Point-to-Point)
void findShortestRoute(int src, int dest) {
    int dist[MAX_V];
    bool visited[MAX_V];
    int parent[MAX_V];

    for (int i = 0; i < numVertices; i++) {
        dist[i] = INF;
        visited[i] = false;
        parent[i] = -1;
    }
    dist[src] = 0;

    for (int count = 0; count < numVertices - 1; count++) {
        int u = minDistance(dist, visited);
        if (u == -1) break;
        visited[u] = true;

        for (int v = 0; v < numVertices; v++) {
            if (!visited[v] && graph[u][v] > 0 && dist[u] != INF &&
                dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
                parent[v] = u;
            }
        }
    }

    printf("\n================ SHORTEST ROUTE RESULT ================\n");
    if (dist[dest] == INF) {
        printf("No reachable path between %s and %s!\n",
               locations[src].name, locations[dest].name);
    } else {
        double estTime = dist[dest] / WALKING_SPEED_MPM;
        printf("Start Location : %s\n", locations[src].name);
        printf("Destination    : %s\n", locations[dest].name);
        printf("Total Distance : %d meters\n", dist[dest]);
        printf("Est. Walk Time : %.1f mins\n", estTime);
        printf("Optimal Route  : ");
        printPath(parent, dest);
        printf("\n");
    }
    printf("=======================================================\n");
}

// Runs Dijkstra's algorithm to show routes to every building from src
void findAllRoutesFromSource(int src) {
    int dist[MAX_V];
    bool visited[MAX_V];
    int parent[MAX_V];

    for (int i = 0; i < numVertices; i++) {
        dist[i] = INF;
        visited[i] = false;
        parent[i] = -1;
    }
    dist[src] = 0;

    for (int count = 0; count < numVertices - 1; count++) {
        int u = minDistance(dist, visited);
        if (u == -1) break;
        visited[u] = true;

        for (int v = 0; v < numVertices; v++) {
            if (!visited[v] && graph[u][v] > 0 && dist[u] != INF &&
                dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
                parent[v] = u;
            }
        }
    }

    printf("\n--- ALL SHORTEST ROUTES FROM: %s ---\n", locations[src].name);
    for (int i = 0; i < numVertices; i++) {
        if (i == src) continue;
        printf("To %-18s : ", locations[i].name);
        if (dist[i] == INF) {
            printf("Unreachable\n");
        } else {
            printf("%4d m | ", dist[i]);
            printPath(parent, i);
            printf("\n");
        }
    }
}

// Dynamically adds a new vertex to the graph
void addNewLocation() {
    if (numVertices >= MAX_V) {
        printf("Maximum campus location limit (%d) reached!\n", MAX_V);
        return;
    }
    getchar(); // Consume newline
    printf("Enter New Building Name: ");
    fflush(stdout);
    fgets(locations[numVertices].name, sizeof(locations[numVertices].name), stdin);
    locations[numVertices].name[strcspn(locations[numVertices].name, "\n")] = '\0';

    printf("Enter Category (e.g., Academic, Hostel, Lab): ");
    fflush(stdout);
    fgets(locations[numVertices].category, sizeof(locations[numVertices].category), stdin);
    locations[numVertices].category[strcspn(locations[numVertices].category, "\n")] = '\0';

    locations[numVertices].id = numVertices;
    numVertices++;
    printf("Location added with ID %d! Use Option 7 to connect roads to it.\n", numVertices - 1);
}

// Adds, updates, or blocks an undirected edge between two vertices
void updateOrBlockRoad() {
    int u, v, w;
    displayLocations();
    printf("\nEnter First Location ID (0-%d): ", numVertices - 1);
    fflush(stdout);
    scanf("%d", &u);
    printf("Enter Second Location ID (0-%d): ", numVertices - 1);
    fflush(stdout);
    scanf("%d", &v);

    if (u < 0 || u >= numVertices || v < 0 || v >= numVertices || u == v) {
        printf("Error: Invalid location IDs!\n");
        return;
    }
    printf("Enter Distance in meters (enter 0 to block/remove road): ");
    fflush(stdout);
    scanf("%d", &w);
    if (w < 0) {
        printf("Error: Distance cannot be negative!\n");
        return;
    }

    graph[u][v] = w;
    graph[v][u] = w;
    if (w == 0) {
        printf("Road between %s and %s is now BLOCKED.\n",
               locations[u].name, locations[v].name);
    } else {
        printf("Road between %s and %s updated to %d meters.\n",
               locations[u].name, locations[v].name, w);
    }
}

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

// Searches vertices by partial name match
void searchLocation() {
    char query[40], tempName[40];
    bool found = false;
    getchar();
    printf("Enter building name to search: ");
    fflush(stdout);
    fgets(query, sizeof(query), stdin);
    query[strcspn(query, "\n")] = '\0';
    toLowerCase(query);

    printf("\n--- Search Results ---\n");
    for (int i = 0; i < numVertices; i++) {
        strcpy(tempName, locations[i].name);
        toLowerCase(tempName);
        if (strstr(tempName, query) != NULL) {
            printf("ID: %d | %s (%s)\n",
                   locations[i].id, locations[i].name, locations[i].category);
            found = true;
        }
    }
    if (!found) {
        printf("No matching campus location found.\n");
    }
}
