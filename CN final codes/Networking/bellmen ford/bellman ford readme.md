# **README – Bellman-Ford Algorithm in C**

## **1. Aim**

To implement the **Bellman-Ford Algorithm** in C to find the shortest path from a given source router to all other routers in a network.

The program:

- Accepts the number of routers and their names.
- Accepts links between routers with their costs.
- Takes a source router.
- Calculates the shortest distance from the source to every other router.
- Displays the distance table after every iteration.
- Detects negative weight cycles.
- Displays the final shortest paths.

## **2. Basic Concepts**

**1. Router:** A device that forwards data packets between different networks.

**2. Link Cost:** The cost or weight assigned to a connection between two routers.

**3. Shortest Path:** The path having the minimum total cost from the source router to another router.

**4. Distance (d):** The minimum known cost from the source router to a particular router.

**5. Parent (p):** The previous router in the shortest path.

**6. Negative Weight Cycle:** A cycle whose total edge weight is negative. In such a cycle, a finite shortest path cannot be determined.

## **3. Main Logic of the Program**

### **Step 1: Define Constants and Router Array**

**Code:**

```
#define INF 9999
#define MAX 62

char router[MAX];
```

**Explanation:**

- `INF` represents infinity, meaning no direct connection or no known path.
- `MAX` represents the maximum number of routers.
- `router[]` stores the names of all routers.

### **Step 2: Find the Index of a Router**

**Code:**

```
int get_index(char name, int n) {
    for (int i = 0; i < n; i++) {
        if (router[i] == name)
            return i;
    }
    return -1;
}
```

**Explanation:**

- Searches for a router name in the router array.
- Returns its index if found.
- Returns `-1` if the router does not exist.

Example:

```
Routers = A B C D

A = 0
B = 1
C = 2
D = 3
```

### **Step 3: Initialize the Cost Matrix**

**Code:**

```
for (int i = 0; i < n; i++)
    for (int j = 0; j < n; j++)
        cost[i][j] = INF;
```

**Explanation:**

- Creates a cost matrix to store the link costs.
- Initially, all connections are set to infinity.
- When a link is entered, its actual cost is stored in the matrix.

For example:

```
A -> B = 4
A -> C = 5
```

The corresponding matrix entries are updated with 4 and 5.

### **Step 4: Read Links and Their Costs**

**Code:**

```
printf("Enter each link as: router1 router2 cost\n");

for (int i = 0; i < m; i++) {
    char a, b;
    int w;

    scanf(" %c %c %d", &a, &b, &w);

    int u = get_index(a, n);
    int v = get_index(b, n);

    cost[u][v] = w;
}
```

**Explanation:**

- Accepts two router names and their link cost.
- `get_index()` finds the corresponding indices.
- Stores the link cost in the cost matrix.

**Important:** Your code treats links as directed. If you want a bidirectional connection, enter both directions separately.

### **Step 5: Initialize Distance and Parent Arrays**

**Code:**

```
for (int i = 0; i < n; i++) {
    dist[i] = INF;
    parent[i] = -1;
}

dist[src] = 0;
```

**Explanation:**

Two arrays are used:

- `dist[]` stores the shortest known distance from the source.
- `parent[]` stores the previous router in the shortest path.

Initially:

- Every router has distance infinity.
- Every parent is `-1`.
- The source router has distance 0 because its distance from itself is zero.

Example, if A is the source:

```
Router   Distance   Parent
A        0          -
B        INF        -
C        INF        -
D        INF        -
```

### **Step 6: Perform Bellman-Ford Relaxation**

**Code:**

```
for (int iter = 1; iter <= n - 1; iter++) {

    for (int u = 0; u < n; u++) {

        for (int v = 0; v < n; v++) {

            if (cost[u][v] != INF &&
                dist[u] != INF &&
                dist[v] > dist[u] + cost[u][v]) {

                dist[v] = dist[u] + cost[u][v];

                parent[v] = u;
            }
        }
    }

    printf("\nAfter iteration %d\n", iter);
    print_table(n, dist, parent);
}
```

**Explanation:**

This is the main part of the Bellman-Ford Algorithm.

- The outer loop runs `n - 1` times.
- The next two loops check every possible router connection.
- If a shorter path is found, the distance is updated.
- The parent of that router is also updated.
- The distance table is displayed after each iteration.

**Relaxation formula:**

```
New Distance = dist[u] + cost[u][v]

If New Distance < dist[v]:

    dist[v] = New Distance
    parent[v] = u
```

Example:

```
Distance of A = 0
Cost A -> B = 4
Current distance of B = INF

New distance = 0 + 4 = 4

Since 4 < INF:

dist[B] = 4
parent[B] = A
```

### **Step 7: Detect Negative Weight Cycle**

**Code:**

```
int cycle = 0;

for (int u = 0; u < n; u++) {
    for (int v = 0; v < n; v++) {

        if (cost[u][v] != INF &&
            dist[u] != INF &&
            dist[v] > dist[u] + cost[u][v])

            cycle = 1;
    }
}
```

**Explanation:**

- After `n - 1` iterations, the algorithm checks all edges again.
- If any distance can still be reduced, a negative weight cycle exists.
- Otherwise, there is no negative weight cycle reachable from the source.

### **Step 8: Print the Shortest Path**

**Code:**

```
void print_path(int parent[], int v) {

    if (parent[v] == -1) {
        printf("%c", router[v]);
        return;
    }

    print_path(parent, parent[v]);

    printf(" -> %c", router[v]);
}
```

**Explanation:**

This function uses recursion to print the complete path.

- It first moves backward through the parent array.
- When it reaches the source, it starts printing.
- It prints the routers in the correct order.

Example:

```
parent[D] = C
parent[C] = B
parent[B] = A
```

Output:

```
A -> B -> C -> D
```

### **Step 9: Display the Final Routing Table**

**Code:**

```
for (int i = 0; i < n; i++) {

    printf("%-6c | ", router[i]);

    if (dist[i] == INF) {
        printf("%-8s | unreachable\n", "INF");
    }
    else {
        printf("%-8d | ", dist[i]);

        print_path(parent, i);

        printf("\n");
    }
}
```

**Explanation:**

Displays the final shortest distance and path from the source router to every other router.

If a router cannot be reached, it displays `INF` and `unreachable`.

## **4. Example Problem and Calculation**

Example for practical execution

Consider the following network:

- Number of routers = 4
- Routers = A, B, C, D
- Number of links = 6
- Source router = A

**Given links:**

| Link  | Cost |
| ----- | ---- |
| A → B | 4    |
| A → C | 5    |
| B → C | -2   |
| B → D | 6    |
| C → D | 3    |
| A → D | 10   |

### **Step 1: Draw the network**

Directed links with their respective costs. Source router: A.

### **Step 2: Initial Distance Table**

Initially, the distance of the source router A is 0, and all other routers have infinity.

| Router | Distance (d) | Parent (p) |
| ------ | ------------ | ---------- |
| A      | 0            | -          |
| B      | INF          | -          |
| C      | INF          | -          |
| D      | INF          | -          |

### **Step 3: Iteration 1**

Check all the connections and update distances whenever a shorter path is found.

**1. A → B**

```
Distance = 0 + 4 = 4

B = 4
Parent[B] = A
```

**2. A → C**

```
Distance = 0 + 5 = 5

C = 5
Parent[C] = A
```

**3. B → C**

```
Distance = 4 + (-2) = 2

2 < 5

C = 2
Parent[C] = B
```

**4. B → D**

```
Distance = 4 + 6 = 10

D = 10
Parent[D] = B
```

**5. C → D**

```
Distance = 2 + 3 = 5

5 < 10

D = 5
Parent[D] = C
```

**6. A → D**

```
Distance = 0 + 10 = 10

5 < 10

No update.
```

**Distance table after iteration 1**

| Router | Distance (d) | Parent (p) |
| ------ | ------------ | ---------- |
| A      | 0            | -          |
| B      | 4            | A          |
| C      | 2            | B          |
| D      | 5            | C          |

### **Step 4: Iteration 2**

The algorithm checks all the links again.

No shorter path is found.

| Router | Distance (d) | Parent (p) |
| ------ | ------------ | ---------- |
| A      | 0            | -          |
| B      | 4            | A          |
| C      | 2            | B          |
| D      | 5            | C          |

### **Step 5: Iteration 3**

Since there are 4 routers:

```
Number of iterations = n - 1
                     = 4 - 1
                     = 3
```

The algorithm performs its third iteration.

No distances change.

| Router | Distance (d) | Parent (p) |
| ------ | ------------ | ---------- |
| A      | 0            | -          |
| B      | 4            | A          |
| C      | 2            | B          |
| D      | 5            | C          |

### **Step 6: Negative Cycle Detection**

The program checks all the links one more time.

No distance can be reduced.

Therefore:

```
No negative weight cycle
```

## **5. Complete Program Output**

Enter the following inputs when executing your exact code:

**Input to enter**

```
Enter number of routers: 4
Enter router names: A B C D
Enter number of links: 6
Enter each link as: router1 router2 cost

A B 4
A C 5
B C -2
B D 6
C D 3
A D 10

Enter source router: A
```

**Expected terminal output:**

```
Enter number of routers: 4
Enter router names: A B C D
Enter number of links: 6
Enter each link as: router1 router2 cost
A B 4
A C 5
B C -2
B D 6
C D 3
A D 10
Enter source router: A

Initial table
  V | d    | p
  A | 0    | -
  B | INF  | -
  C | INF  | -
  D | INF  | -

After iteration 1
  V | d    | p
  A | 0    | -
  B | 4    | A
  C | 2    | B
  D | 5    | C

After iteration 2
  V | d    | p
  A | 0    | -
  B | 4    | A
  C | 2    | B
  D | 5    | C

After iteration 3
  V | d    | p
  A | 0    | -
  B | 4    | A
  C | 2    | B
  D | 5    | C

No negative weight cycle

Final table (source A)
Router | Distance | Path
A      | 0        | A
B      | 4        | A -> B
C      | 2        | A -> B -> C
D      | 5        | A -> B -> C -> D
```

## **6. Final Shortest Path Calculation**

| Destination | Shortest Path | Total Cost |
| ----------- | ------------- | ---------- |
| A           | A             | 0          |
| B           | A → B         | 4          |
| C           | A → B → C     | 2          |
| D           | A → B → C → D | 5          |

For router D:

```
A → B = 4
B → C = -2
C → D = 3

Total Cost = 4 + (-2) + 3
           = 5
```

Therefore, the shortest path from A to D is `A → B → C → D`, with a total cost of 5.

## **7. Important Functions and Variables**

| Function / Variable | Purpose                                        |
| ------------------- | ---------------------------------------------- |
| `get_index()`       | Finds the index of a router.                   |
| `print_table()`     | Displays distance and parent tables.           |
| `print_path()`      | Prints the complete shortest path recursively. |
| `cost[][]`          | Stores the cost of links.                      |
| `dist[]`            | Stores shortest distances.                     |
| `parent[]`          | Stores previous routers in the shortest path.  |
| `INF`               | Represents infinity.                           |
| `cycle`             | Checks whether a negative weight cycle exists. |
| `src`               | Stores the source router index.                |

## **8. Important Viva Questions**

**Q1. What is the Bellman-Ford Algorithm?**

It is a shortest-path algorithm used to find the minimum distance from one source vertex to all other vertices. It also detects negative weight cycles.

**Q2. How many iterations are required?**

`V - 1` iterations, where V is the number of vertices.

**Q3. Why V - 1 iterations?**

Because the longest possible shortest path without a cycle contains at most V - 1 edges.

**Q4. What is relaxation?**

Relaxation means updating the distance if a shorter path is found.

**Q5. What is the relaxation formula?**

```
if (dist[u] + cost[u][v] < dist[v])

    dist[v] = dist[u] + cost[u][v];
    parent[v] = u;
```

**Q6. Can Bellman-Ford handle negative edge weights?**

Yes, it supports negative edge weights.

**Q7. What is a negative weight cycle?**

A cycle whose total edge cost is negative.

**Q8. How is a negative weight cycle detected?**

By checking all edges once more after V - 1 iterations. If any distance can still be reduced, a reachable negative weight cycle exists.

**Q9. What is the difference between Dijkstra and Bellman-Ford?**

| Dijkstra                                          | Bellman-Ford                          |
| ------------------------------------------------- | ------------------------------------- |
| Does not support negative edge weights correctly. | Supports negative edge weights.       |
| Usually faster.                                   | Usually slower.                       |
| Does not detect negative cycles.                  | Can detect reachable negative cycles. |

**Q10. What is the time complexity?**

For the standard Bellman-Ford algorithm:

```
O(V × E)
```

where V is the number of vertices and E is the number of edges.

Your implementation uses an adjacency matrix and scans all possible pairs, so its time complexity is:

```
O(V³)
```

**Q11. What is the space complexity?**

`O(V²)` because the program uses a cost matrix.

**Q12. What is the purpose of the parent array?**

It stores the previous router in the shortest path and helps reconstruct the complete path.

## **9. Important Points to Remember for Practical**

1. Enter router names first.
2. Enter the number of directed links.
3. Enter each link with its cost.
4. Enter the source router.
5. Initialize source distance to 0 and all others to INF.
6. Perform V - 1 relaxation iterations.
7. Check for negative weight cycles.
8. Display the final shortest distance and path.

**One-minute explanation to mam:**

"The Bellman-Ford algorithm finds the shortest distance from one source router to all other routers. First, we initialize all distances to infinity and the source distance to zero. Then we relax all the edges V minus 1 times. Whenever a shorter path is found, we update the distance and parent. After that, we check for negative weight cycles. Finally, we display the shortest distance and complete path to every router."

**Small code limitation to know:** Your code assumes valid router names and directed links. Also, the negative-cycle check detects cycles reachable from the chosen source, not necessarily every negative cycle in the entire network.