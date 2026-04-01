# Course Prerequisite Planner & Campus Route Finder

A console-based C application combining two graph algorithms: **Dijkstra's shortest path** for campus navigation between buildings, and **Topological Sort** for ordering courses by their prerequisites.

---

## How It Works

### Part 1 — Campus Route Finder (Dijkstra)

Buildings and distances are loaded from `input_buildings.txt` and stored as a **directed weighted adjacency list**. A **min-heap (priority queue)** drives Dijkstra's algorithm to find the shortest path between any two buildings. The heap also tracks the full path taken, so both the route and total distance can be printed.

### Part 2 — Course Prerequisite Planner (Topological Sort)

Courses and their prerequisites are loaded from `input_courses.txt` into a **directed graph** (adjacency list with in-degree tracking). Topological sort uses a **queue-based BFS approach (Kahn's algorithm)** — vertices with in-degree 0 are enqueued first, and as each is processed its neighbors' in-degrees are decremented.

---

## Data Structures

| Structure | Role |
|-----------|------|
| **Adjacency list (Vertex2 / Edge2)** | Weighted directed graph for buildings |
| **Adjacency list (Vertex / Edge)** | Unweighted directed graph for courses |
| **Min-Heap array** | Priority queue for Dijkstra, stores distance + path so far |
| **Queue (linked list)** | BFS queue used during topological sort |

---

## Files

| File | Description |
|------|-------------|
| `P4_1220438_HassanKhaled_3.c` | Source code |
| `input_buildings.txt` | Building graph edges (must be in same directory as executable) |
| `input_courses.txt` | Course prerequisite list (must be in same directory as executable) |

---

## Input File Formats

**`input_buildings.txt`** — each line is a directed edge: `Source#Destination#Weight`
```
Masri#A.Shaheen#70
Masri#Bamieh#39
A.Shaheen#Aggad#60
```

**`input_courses.txt`** — each line is a course followed by its prerequisites: `Course#Prereq1` or `Course#Prereq1#Prereq2`
```
COMP2421#COMP133
ENCS3340#COMP233#COMP133
```

---

## Compile & Run

```bash
gcc P4_1220438_HassanKhaled_3.c -o route_planner
./route_planner
```

---

## Menu Options

| Option | Description |
|--------|-------------|
| 1 | Load both `input_buildings.txt` and `input_courses.txt` |
| 2 | Enter two buildings → prints the shortest distance between them |
| 3 | Enter two buildings → prints the full shortest route and total distance |
| 4 | Run topological sort on the courses |
| 5 | Print the topologically sorted course order |
| 6 | Exit |

> **Required order:** option 1 must be run before any other. Option 4 must be run before option 5.

---

## Example

**Shortest path** from `Masri` to `AL.Juraysi`:
```
The shortest path from Masri to AL.Juraysi is:
Masri A.Shaheen AL.Juraysi
Total distance: 159
```

**Topological sort** output (one valid ordering):
```
COMP133
COMP2421
COMP2310
ENCS2340
COMP333
ENCS2380
...
```

---

## Notes

- Building names are case-sensitive (must match exactly what's in `input_buildings.txt`).
- The graph for buildings is **directed** — an edge from A to B does not imply one from B to A.
- Topological sort can only be run once per load; reload files to re-sort.
- The heap size is capped at 50 entries (`MaxSize`); extend the constant for larger graphs.
