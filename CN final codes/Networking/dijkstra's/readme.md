# **README – Dijkstra’s Shortest Path Algorithm in C**

## **1. Aim**

To implement **Dijkstra’s Shortest Path Algorithm** in C to find the shortest distance from a given source router to all other routers in a network.

The program also displays:

- The selected router at each step.
- The stack of visited routers.
- The updated distance of every router.
- The shortest path from the source router to each destination.

## **2. Algorithm Used – Dijkstra’s Algorithm**

Dijkstra’s algorithm is used to find the shortest paths from one source node to all other nodes in a weighted network.

**Main idea:** Select the unvisited router with the smallest known distance, mark it as visited, and update the distances of its neighbouring routers.

**Important:** Dijkstra’s algorithm works correctly when link costs are non-negative. It does not support negative link costs.

## **3. Important Variables**

| Variable    | Purpose                                         |
| ----------- | ----------------------------------------------- |
| `n`         | Number of routers                               |
| `m`         | Number of links                                 |
| `cost[][]`  | Stores the cost between routers                 |
| `dist[]`    | Stores the shortest known distance from source  |
| `parent[]`  | Stores the previous router in the shortest path |
| `visited[]` | Checks whether a router is visited              |
| `stack[]`   | Stores routers selected by the algorithm        |
| `count`     | Number of routers in the stack                  |
| `INF`       | Represents infinity or no direct connection     |
| `src`       | Index of the source router                      |

## **4. Main Logic with Code Explanation**

### **Step 1: Initialize the cost matrix**

```
for (int i = 0; i < n; i++)
    for (int j = 0; j < n; j++)
        cost[i][j] = (i == j) ? 0 : INF;
```

**Explanation:**

- The cost from a router to itself is `0`.
- Initially, all other connections are set to `INF`.
- `INF` means there is no direct link between those routers.

### **Step 2: Read links and their costs**

```
scanf(" %c %c %d", &a, &b, &w);

int u = get_index(a, n);
int v = get_index(b, n);

cost[u][v] = w;
cost[v][u] = w;
```

**Explanation:**

- Reads two router names and the link cost.
- Finds their positions using `get_index()`.
- Stores the cost in both directions.

Since the program stores both `cost[u][v]` and `cost[v][u]`, the network is **undirected**.

### **Step 3: Initialize distance and visited arrays**

```
for (int i = 0; i < n; i++) {
    dist[i] = INF;
    parent[i] = -1;
    visited[i] = 0;
}

dist[src] = 0;
```

**Explanation:**

- Initially, the distance of every router is set to `INF`.
- The parent of every router is set to `-1`.
- All routers are marked as unvisited (`0`).
- The source router's distance is set to `0`.

### **Step 4: Select the router with the minimum distance**

```
int u = -1;

for (int i = 0; i < n; i++) {
    if (!visited[i] && dist[i] != INF) {
        if (u == -1 || dist[i] < dist[u])
            u = i;
    }
}
```

**Explanation:**

- Checks all routers.
- Ignores routers that are already visited.
- Selects the unvisited router having the smallest distance.
- This router is selected for the current step.

### **Step 5: Mark the router as visited**

```
visited[u] = 1;
stack[count++] = u;
```

**Explanation:**

- Marks the selected router as visited.
- Adds it to the stack.
- The stack displays the order in which routers are selected.

### **Step 6: Update neighbouring router distances**

```
for (int v = 0; v < n; v++) {
    if (!visited[v] && cost[u][v] != INF) {
        if (dist[u] + cost[u][v] < dist[v]) {
            dist[v] = dist[u] + cost[u][v];
            parent[v] = u;
        }
    }
}
```

**Explanation:**

- Checks all unvisited neighbours of the selected router.
- Calculates the new distance through the selected router.
- If the new distance is smaller, it updates `dist[v]`.
- It also updates `parent[v]` to remember the previous router.

**Formula:**

\\[ \text{New Distance} = dist[u] + cost[u][v] \\]

If the new distance is smaller than the existing distance, update it.

### **Step 7: Print the shortest paths**

```
for (int i = 0; i < n; i++) {
    printf("%-6c | ", router[i]);

    if (dist[i] == INF) {
        printf("%-8s | unreachable\n", "INF");
    } else {
        printf("%-8d | ", dist[i]);
        print_path(parent, i);
        printf("\n");
    }
}
```

**Explanation:**

- Displays every router and its shortest distance from the source.
- Calls `print_path()` to display the complete path.
- If a router cannot be reached, it displays `unreachable`.

### **Step 8: Display the complete path using recursion**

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

- Uses the `parent[]` array to trace the path backwards.
- Recursively reaches the source router.
- Prints the routers in the correct order using arrows.

## **5. Worked Example**

Let's take a network with 4 routers and 5 links.

**Input:**

```
Enter number of routers: 4
Enter router names: A B C D
Enter number of links: 5
Enter each link: router1 router2 cost
A B 4
A C 1
C B 2
B D 1
C D 5
Enter source router: A
```

Network connections

**A**

4

**B**

1

**D**

1

**C**

2

B

5

D

The links are undirected. The numbers represent their costs.

### **Step-by-step execution**

Source router = A

Initially:

- Distance of A = 0.
- Distance of B, C and D = INF.
- All routers are unvisited.

**Step 1: Select A**

- A is selected because its distance is 0.
- Update B = 0 + 4 = 4.
- Update C = 0 + 1 = 1.

**Step 2: Select C**

- C is selected because its distance is 1, the smallest unvisited distance.
- Update B = 1 + 2 = 3 (better than 4).
- Update D = 1 + 5 = 6.

**Step 3: Select B**

- B is selected because its distance is 3.
- Update D = 3 + 1 = 4 (better than 6).

**Step 4: Select D**

- D is selected because its distance is 4.
- No better distance is found.

### **Expected output**

```
Step | Selected | Stack    | D(A)  D(B)  D(C)  D(D)
0    | -        | -        |    0   INF   INF   INF
1    | A        | A        |    0     4     1   INF
2    | C        | A C      |    0     3     1     6
3    | B        | A C B    |    0     3     1     4
4    | D        | A C B D  |    0     3     1     4

Shortest paths from router A
Router | Distance | Path
A      | 0        | A
B      | 3        | A -> C -> B
C      | 1        | A -> C
D      | 4        | A -> C -> B -> D
```

*Spacing in the terminal may vary slightly depending on the console.*

## **6. Final Shortest Path Table**

| Router | Shortest distance | Shortest path |
| ------ | ----------------- | ------------- |
| A      | 0                 | A             |
| B      | 3                 | A → C → B     |
| C      | 1                 | A → C         |
| D      | 4                 | A → C → B → D |

**Final result:** The shortest distance from source A to router D is 4, through A → C → B → D.

## **7. Important Functions**

| Function       | Purpose                                                   |
| -------------- | --------------------------------------------------------- |
| `get_index()`  | Finds the index of a router                               |
| `print_path()` | Displays the shortest path recursively                    |
| `print_row()`  | Displays each step's selected router, stack and distances |
| `main()`       | Executes Dijkstra's algorithm                             |

## **8. Important Viva Questions**

**1. What is Dijkstra's algorithm?**

It is a shortest path algorithm used to find the minimum distance from one source router to all other routers.

**2. What is the use of the&#x20;**`dist[]`**&#x20;array?**

It stores the shortest known distance from the source router to every other router.

**3. What is the use of the&#x20;**`visited[]`**&#x20;array?**

It keeps track of routers whose shortest distances have been finalized.

**4. What is the use of the&#x20;**`parent[]`**&#x20;array?**

It stores the previous router so that the complete shortest path can be printed.

**5. What is the use of the stack?**

It stores the order in which routers are selected by the algorithm. In this program, it is used for displaying the selection order.

**6. What does INF mean?**

INF represents infinity. It means that no direct connection or known path currently exists.

**7. Can Dijkstra's algorithm handle negative weights?**

No. Dijkstra's algorithm requires non-negative link costs.

**8. Is this program directed or undirected?**

It is undirected because the program stores the link cost in both directions:

```
cost[u][v] = w;
cost[v][u] = w;
```

**9. What is the time complexity?**

For this implementation, the time complexity is \\(O(V^2)\\), because it repeatedly searches all routers for the minimum distance and checks their neighbours.

**10. What is the space complexity?**

The space complexity is \\(O(V^2)\\), mainly because of the cost matrix.

## **9. Quick Practical Revision**

Remember these points:

1. Read routers and link costs.
2. Initialize the cost matrix.
3. Set source distance to 0 and all other distances to INF.
4. Select the unvisited router with the minimum distance.
5. Mark it visited and add it to the stack.
6. Update the distances of its unvisited neighbours.
7. Repeat until all reachable routers are visited.
8. Print the shortest distances and paths.

**One-line explanation to tell mam:**

"Ma'am, this program uses Dijkstra's algorithm to find the shortest distance from a source router to all other routers. It repeatedly selects the unvisited router with the minimum distance, updates its neighbours, and finally displays the shortest paths."

**Important note:** Your code assumes valid router names and non-negative link costs. It does not validate these inputs, so enter valid router names and non-negative costs during the practical.