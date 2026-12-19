#include "navigation.h"
#include <limits>

void createGraph(Graph &G) {
    G.totalVertex = 0;

    for (int i = 0; i < MAX_LOCATION; i++) {
        for (int j = 0; j < MAX_LOCATION; j++) {
            G.edge[i][j] = false;
            G.originalEdge[i][j] = false;
        }
    }
}

bool isValidVertex(Graph &G, int id) {
    return id >= 0 && id < G.totalVertex;
}

void insertVertex(Graph &G, string name) {
    if (G.totalVertex < MAX_LOCATION &&
        searchVertex(G, name) == -1) {

        int index = G.totalVertex;

        G.vertex[index].id = index;
        G.vertex[index].name = name;

        G.totalVertex++;
    }
}

void insertEdge(Graph &G, int from, int to) {
    if (isValidVertex(G, from) &&
        isValidVertex(G, to) &&
        from != to) {

        G.edge[from][to] = true;
        G.edge[to][from] = true;
    }
}

void deleteEdge(Graph &G, int from, int to) {
    if (isValidVertex(G, from) &&
        isValidVertex(G, to)) {

        G.edge[from][to] = false;
        G.edge[to][from] = false;
    }
}

int searchVertex(Graph &G, string name) {
    for (int i = 0; i < G.totalVertex; i++) {
        if (G.vertex[i].name == name) {
            return i;
        }
    }

    return -1;
}

bool isConnected(Graph &G, int from, int to) {
    if (isValidVertex(G, from) &&
        isValidVertex(G, to)) {

        return G.edge[from][to];
    }

    return false;
}

void createQueue(Queue &Q) {
    Q.front = 0;
    Q.rear = -1;
    Q.count = 0;
}

bool isEmpty(Queue &Q) {
    return Q.count == 0;
}

bool isFull(Queue &Q) {
    return Q.count == MAX_LOCATION;
}

void enqueue(Queue &Q, int value) {
    if (!isFull(Q)) {
        Q.rear = (Q.rear + 1) % MAX_LOCATION;
        Q.data[Q.rear] = value;
        Q.count++;
    }
}

int dequeue(Queue &Q) {
    if (!isEmpty(Q)) {
        int value = Q.data[Q.front];

        Q.front = (Q.front + 1) % MAX_LOCATION;
        Q.count--;

        return value;
    }

    return -1;
}

void initializeMap(Graph &G) {
    createGraph(G);

    // Daftar lokasi
    insertVertex(G, "Attacker Spawn"); // 0
    insertVertex(G, "Defender Spawn"); // 1
    insertVertex(G, "A Lobby");        // 2
    insertVertex(G, "A Main");         // 3
    insertVertex(G, "A Site");         // 4
    insertVertex(G, "Mid");            // 5
    insertVertex(G, "A Tree");         // 6
    insertVertex(G, "Market");         // 7
    insertVertex(G, "B Lobby");        // 8
    insertVertex(G, "B Main");         // 9
    insertVertex(G, "B Site");         // 10

    // Jalur Attacker Spawn
    insertEdge(G, 0, 2);
    insertEdge(G, 0, 5);
    insertEdge(G, 0, 8);

    // Jalur A Site
    insertEdge(G, 2, 3);
    insertEdge(G, 3, 4);
    insertEdge(G, 4, 6);
    insertEdge(G, 4, 1);

    // Jalur Mid
    insertEdge(G, 5, 6);
    insertEdge(G, 5, 7);

    // Jalur B Site
    insertEdge(G, 8, 9);
    insertEdge(G, 9, 10);
    insertEdge(G, 7, 10);
    insertEdge(G, 10, 1);

    // Menyimpan kondisi jalur awal
    for (int i = 0; i < G.totalVertex; i++) {
        for (int j = 0; j < G.totalVertex; j++) {
            G.originalEdge[i][j] = G.edge[i][j];
        }
    }
}

int inputNumber(string message) {
    int value;

    while (true) {
        cout << message;

        if (cin >> value) {
            cin.ignore(
                numeric_limits<streamsize>::max(), '\n'
            );

            return value;
        }

        if (cin.eof()) {
            return -1;
        }

        cout << "Input tidak valid. Masukkan angka!\n";

        cin.clear();

        cin.ignore(
            numeric_limits<streamsize>::max(), '\n'
        );
    }
}

void displayLocations(Graph &G) {
    cout << "\n========== DAFTAR LOKASI ==========\n";

    for (int i = 0; i < G.totalVertex; i++) {
        cout << "[" << G.vertex[i].id << "] "
             << G.vertex[i].name << endl;
    }

    cout << "===================================\n";
}

void displayMap(Graph &G) {
    cout << "\n===================================\n";
    cout << "            ASCENT MAP\n";
    cout << "===================================\n";

    for (int i = 0; i < G.totalVertex; i++) {
        cout << "[" << i << "] "
             << G.vertex[i].name << endl;

        cout << "    Jalur: ";

        bool first = true;

        for (int j = 0; j < G.totalVertex; j++) {
            if (G.edge[i][j]) {

                if (!first) {
                    cout << ", ";
                }

                cout << G.vertex[j].name;
                first = false;
            }
        }

        if (first) {
            cout << "Tidak ada jalur terbuka";
        }

        cout << endl << endl;
    }

    cout << "Total lokasi: "
         << G.totalVertex << endl;
}

void selectSpawn(Graph &G, int &currentLocation) {
    cout << "\n========== SELECT SPAWN ==========\n";
    cout << "1. Attacker Spawn\n";
    cout << "2. Defender Spawn\n";
    cout << "0. Kembali\n";

    int choice = inputNumber("Pilihan: ");

    if (choice == 1) {
        currentLocation = 0;

    } else if (choice == 2) {
        currentLocation = 1;

    } else if (choice == 0) {
        return;

    } else {
        cout << "Pilihan tidak valid!\n";
        return;
    }

    cout << "Spawn berhasil dipilih: "
         << G.vertex[currentLocation].name
         << endl;
}

void displayCurrentLocation(
    Graph &G,
    int currentLocation
) {
    cout << "\n========== CURRENT LOCATION ==========\n";

    cout << "Posisi pemain: "
         << G.vertex[currentLocation].name
         << endl;

    cout << "\nLokasi yang dapat dikunjungi:\n";

    bool available = false;

    for (int i = 0; i < G.totalVertex; i++) {
        if (isConnected(G, currentLocation, i)) {

            cout << "[" << i << "] "
                 << G.vertex[i].name << endl;

            available = true;
        }
    }

    if (!available) {
        cout << "Tidak ada jalur terbuka.\n";
    }
}

void movePlayer(Graph &G, int &currentLocation) {
    cout << "\n========== MOVE PLAYER ==========\n";

    displayCurrentLocation(G, currentLocation);

    int destination = inputNumber(
        "\nMasukkan ID tujuan (-1 untuk kembali): "
    );

    if (destination == -1) {
        return;
    }

    if (!isValidVertex(G, destination)) {
        cout << "ID lokasi tidak valid!\n";
        return;
    }

    if (destination == currentLocation) {
        cout << "Pemain sudah berada di lokasi tersebut.\n";
        return;
    }

    if (!isConnected(G, currentLocation, destination)) {
        cout << "Perpindahan gagal!\n";
        cout << "Lokasi tidak terhubung atau jalur ditutup.\n";
        return;
    }

    cout << "\nBerpindah dari "
         << G.vertex[currentLocation].name
         << " menuju "
         << G.vertex[destination].name
         << endl;

    currentLocation = destination;

    cout << "Perpindahan berhasil!\n";
}

void findShortestRoute(
    Graph &G,
    int currentLocation
) {
    cout << "\n========== SHORTEST ROUTE ==========\n";

    displayLocations(G);

    cout << "Lokasi awal: "
         << G.vertex[currentLocation].name
         << endl;

    int destination = inputNumber(
        "Masukkan ID tujuan (-1 untuk kembali): "
    );

    if (destination == -1) {
        return;
    }

    if (!isValidVertex(G, destination)) {
        cout << "ID lokasi tidak valid!\n";
        return;
    }

    bool visited[MAX_LOCATION];
    int parent[MAX_LOCATION];

    for (int i = 0; i < MAX_LOCATION; i++) {
        visited[i] = false;
        parent[i] = -1;
    }

    Queue Q;
    createQueue(Q);

    visited[currentLocation] = true;
    enqueue(Q, currentLocation);

    while (!isEmpty(Q)) {

        int current = dequeue(Q);

        if (current == destination) {
            break;
        }

        for (int i = 0; i < G.totalVertex; i++) {

            if (G.edge[current][i] && !visited[i]) {

                visited[i] = true;
                parent[i] = current;

                enqueue(Q, i);
            }
        }
    }

    if (!visited[destination]) {
        cout << "\nTidak ada rute menuju tujuan.\n";
        cout << "Kemungkinan jalur sedang ditutup.\n";
        return;
    }

    int path[MAX_LOCATION];
    int length = 0;
    int current = destination;

    while (current != -1) {
        path[length] = current;
        length++;

        current = parent[current];
    }

    cout << "\n========== ROUTE FOUND ==========\n";

    cout << "Lokasi awal : "
         << G.vertex[currentLocation].name
         << endl;

    cout << "Tujuan      : "
         << G.vertex[destination].name
         << endl;

    cout << "\nRute terpendek:\n";

    for (int i = length - 1; i >= 0; i--) {
        cout << G.vertex[path[i]].name;

        if (i > 0) {
            cout << " -> ";
        }
    }

    cout << "\n\nTotal perpindahan: "
         << length - 1 << endl;

    cout << "Algoritma: Breadth-First Search (BFS)\n";
}

void blockPath(Graph &G) {
    cout << "\n========== BLOCK PATH ==========\n";

    displayLocations(G);

    int from = inputNumber("ID lokasi pertama: ");
    int to = inputNumber("ID lokasi kedua: ");

    if (!isValidVertex(G, from) ||
        !isValidVertex(G, to) ||
        from == to) {

        cout << "ID lokasi tidak valid!\n";
        return;
    }

    if (!G.originalEdge[from][to]) {
        cout << "Kedua lokasi tidak memiliki jalur.\n";
        return;
    }

    if (!isConnected(G, from, to)) {
        cout << "Jalur sudah ditutup sebelumnya.\n";
        return;
    }

    deleteEdge(G, from, to);

    cout << "\nJalur berhasil ditutup!\n";

    cout << G.vertex[from].name
         << " X "
         << G.vertex[to].name << endl;
}

void unblockPath(Graph &G) {
    cout << "\n========== UNBLOCK PATH ==========\n";

    displayBlockedPaths(G);

    int from = inputNumber("ID lokasi pertama: ");
    int to = inputNumber("ID lokasi kedua: ");

    if (!isValidVertex(G, from) ||
        !isValidVertex(G, to) ||
        from == to) {

        cout << "ID lokasi tidak valid!\n";
        return;
    }

    if (!G.originalEdge[from][to]) {
        cout << "Jalur tersebut bukan bagian dari map.\n";
        return;
    }

    if (isConnected(G, from, to)) {
        cout << "Jalur sudah terbuka.\n";
        return;
    }

    insertEdge(G, from, to);

    cout << "\nJalur berhasil dibuka kembali!\n";

    cout << G.vertex[from].name
         << " <-> "
         << G.vertex[to].name << endl;
}

void displayBlockedPaths(Graph &G) {
    cout << "\n========== BLOCKED PATHS ==========\n";

    bool found = false;

    for (int i = 0; i < G.totalVertex; i++) {
        for (int j = i + 1; j < G.totalVertex; j++) {

            if (G.originalEdge[i][j] &&
                !G.edge[i][j]) {

                cout << "[" << i << "] "
                     << G.vertex[i].name
                     << " X "
                     << "[" << j << "] "
                     << G.vertex[j].name
                     << endl;

                found = true;
            }
        }
    }

    if (!found) {
        cout << "Tidak ada jalur yang ditutup.\n";
    }
}

void searchLocation(Graph &G) {
    cout << "\n========== SEARCH LOCATION ==========\n";

    string name;

    cout << "Masukkan nama lokasi: ";
    getline(cin, name);

    int index = searchVertex(G, name);

    if (index == -1) {
        cout << "Lokasi tidak ditemukan!\n";
        return;
    }

    cout << "\nLokasi ditemukan!\n";
    cout << "ID   : " << G.vertex[index].id << endl;
    cout << "Nama : " << G.vertex[index].name << endl;

    cout << "\nTerhubung dengan:\n";

    bool found = false;

    for (int i = 0; i < G.totalVertex; i++) {
        if (isConnected(G, index, i)) {

            cout << "- " << G.vertex[i].name << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "Tidak ada jalur terbuka.\n";
    }
}

void resetRound(Graph &G, int &currentLocation) {
    for (int i = 0; i < G.totalVertex; i++) {
        for (int j = 0; j < G.totalVertex; j++) {

            G.edge[i][j] = G.originalEdge[i][j];
        }
    }

    currentLocation = 0;

    cout << "\n========== RESET ROUND ==========\n";
    cout << "Seluruh jalur telah dibuka kembali.\n";
    cout << "Pemain kembali ke Attacker Spawn.\n";
    cout << "Round berhasil di-reset!\n";
}

void displayMenu() {
    cout << "\n========================================\n";
    cout << "      VALORANT MAP & SITE NAVIGATION\n";
    cout << "              MAP: ASCENT\n";
    cout << "========================================\n";

    cout << "1.  Display Map\n";
    cout << "2.  Select Spawn\n";
    cout << "3.  Current Location\n";
    cout << "4.  Move Player\n";
    cout << "5.  Find Shortest Route (BFS)\n";
    cout << "6.  Block Path\n";
    cout << "7.  Unblock Path\n";
    cout << "8.  Display Blocked Paths\n";
    cout << "9.  Search Location\n";
    cout << "10. Reset Round\n";
    cout << "0.  Exit\n";

    cout << "========================================\n";
}
