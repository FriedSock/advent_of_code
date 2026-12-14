// SPDX-License-Identifier: MIT AND LicenseRef-NoAiLicense-Addendum
// SPDX-FileCopyrightText: 2026 Jack Bracewell
//
// This file is licensed under the MIT License with the NoAiLicense Addendum.
// You may use, modify, and distribute this file under the MIT License terms,
// EXCEPT that this file may NOT be used to train, fine-tune, validate, or
// otherwise improve any machine learning, generative AI, large language model
// (LLM), or similar technology, whether existing or yet to be invented.
// See LICENSE for full terms

#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#include <assert.h>

int read_number(FILE* file, char* terminating_char) {
  int ch;
  int digit = 0;

  while(1) {
    ch = fgetc(file);
    if (ch > 47 && ch < 58) {
      digit *= 10;
      digit += ch - 48;
    } else {
      *terminating_char = ch;
      return digit;
    }
  };

  return digit;
}

void add_neighbour(int nodes[][4], int current_node, int neighbour, bool* current_node_was_empty) {
  int address = 0;
  *current_node_was_empty = false;

  while (1) {
    if (nodes[current_node][address] == neighbour)
      return;
    if (nodes[current_node][address] != 0) {
      address++;
      continue;
    }
    nodes[current_node][address] = neighbour;
    if(address == 0)
      *current_node_was_empty = true;

    return;
  };
}

void load_nodes(char* filename, int nodes[][4], int* total_nodes) {
  FILE *file = fopen(filename, "r");

  char terminating_char = 0;

  while(1) {
    int current_number = read_number(file, &terminating_char);
    if(terminating_char == EOF)
      break;

    do
    {
      int neighbour = read_number(file, &terminating_char);
      bool new_node_added = false;
      add_neighbour(nodes, current_number, neighbour, &new_node_added);
      if(new_node_added)
        (*total_nodes)++;
      add_neighbour(nodes, neighbour, current_number, &new_node_added);
      if(new_node_added)
        (*total_nodes)++;
    } while (terminating_char != '\n');
  };
}

int find_corner(const int nodes[][4], int address) {
  while(1) {
    if(nodes[address][0] != 0 && nodes[address][2] == 0)
      return address;
    address++;
  }
}

int find_center(const int nodes[][4], int current_node, int steps_to_center, int exclude_neighbour1, int exclude_neighbour2) {
  // find 2 non-excluded nodes
  int non_excluded_neighbours[2] = {0};
  int non_excluded_neighbours_index = 0;

  for(int i=0; i<4; i++) {
    int candidate = nodes[current_node][i];
    if (candidate != exclude_neighbour1 && candidate != exclude_neighbour2) {
      non_excluded_neighbours[non_excluded_neighbours_index] = candidate;
      if(non_excluded_neighbours_index == 1) {
        break;
      } else {
        non_excluded_neighbours_index++;
      }
    }
  }

  // find the shared neighbour
  int shared_neighbour = 0;
  for(int i=0; i<4; i++) {
    int candidate = nodes[non_excluded_neighbours[0]][i];
    if(candidate == current_node)
      continue;

    for(int j=0; j<4; j++) {
      if(candidate == nodes[non_excluded_neighbours[1]][j]) {
        shared_neighbour = candidate;
        break;
      }
    }
    if(shared_neighbour != 0)
      break;
  }

  if(steps_to_center == 1)
    return shared_neighbour;

  return find_center(
    nodes,
    shared_neighbour,
    steps_to_center-1,
    non_excluded_neighbours[0],
    non_excluded_neighbours[1]
  );
}

int get_bfs_distance_helper(const int nodes[][4], bool visited[], const int start_nodes[], int start_nodes_size, int search_node, int depth) {

  // make an array to store the max number of next nodes
  int next_nodes_size = (depth + 1) * 4;
  int next_nodes[next_nodes_size];
  int next_nodes_insert_index = 0;

  // for each node that was passed in
  for(int i=0; i<start_nodes_size; i++) {
    // get a node from start nodes
    int current_node = start_nodes[i];

    for(int j=0; j<4; j++) {
      // get a neighbour
      int neighbour = nodes[current_node][j];

      // zero doesn't exist, it means we ran out of neighbours for the node
      if(neighbour == 0)
        break;

      // we found it, return
      if(neighbour == search_node) {
        return depth + 1;
      } else if(!visited[neighbour]) {
        // if we have not visited this neighbour before
        // mark it as visited and add it to the list of next nodes
        next_nodes[next_nodes_insert_index++] = neighbour;
        visited[neighbour] = true;
      }
    }
  }

  return get_bfs_distance_helper(nodes, visited, next_nodes, next_nodes_insert_index, search_node, depth + 1);
};

int get_bfs_distance(const int nodes[][4], int node_1, int node_2) {
  bool visited[2027] = {false};
  visited[node_1] = true;

  return get_bfs_distance_helper(nodes, visited, (const int[]){node_1}, 1, node_2, 0);
}

typedef struct {
  int x;
  int y;
} Point;

int max(const int numbers[], int n) {
  int m = numbers[0];
    for(int i = 1; i < n; i++) {
      if(numbers[i] > m)
        m = numbers[i];
    }
  return m;
}

int min(const int numbers[], int n) {
  int m = numbers[0];
    for(int i = 1; i < n; i++) {
      if(numbers[i] < m)
        m = numbers[i];
    }
  return m;
}

Point triliterate(int xs[], int ys[], int ds[], int count) {
  int us[count];
  int vs[count];

  // u = x + y
  // v = x - y
  for(int i=0; i<count; i++) {
    us[i] = xs[i] + ys[i];
    vs[i] = xs[i] - ys[i];
  }

  int umins[count];
  int umaxes[count];
  int vmins[count];
  int vmaxes[count];

  for(int i=0; i<count; i++) {
    umins[i] = us[i] - ds[i];
    umaxes[i] = us[i] + ds[i];
    vmins[i] = vs[i] - ds[i];
    vmaxes[i] = vs[i] + ds[i];
  }

  int u1 = max(umins, count);
  int u2 = min(umaxes, count);
  printf("u1: %i\n", u1);
  printf("u2: %i\n", u2);


  int v1 = max(vmins, count);
  int v2 = min(vmaxes, count);
  printf("v1: %i\n", v1);
  printf("v2: %i\n", v2);

  int x = (u1 + v1) / 2;
  int y = (u1 - v1) / 2;

  return (Point){.x = x, .y = y};
}

int find_adjascent_corner(const int nodes[][4], int found_corner, int square_width) {
  while(1) {
    int candidate = find_corner(nodes, ++found_corner);
    if(get_bfs_distance(nodes, found_corner, candidate) == square_width)
      return candidate;
  }
}

/*
corner1                           corner2
0,0-------------------------------40,0
|                                  |
|   y                           y  |
|                                  |
|   x                    40 - x    |
--------------- POINT------------- |

0,0->POINT = y + x
40,0->POINT = y + (40 - x)

d1 = y + x
d2 = y + 40 - x

y = d1 - x
y = d2 - 40 + x

d1 - x = d2 - 40 + x
2x = d1 - d2 + 40

x = (d1 − d2 + 40) / 2
y = (d1 + d2 - 40) / 2
*/
Point relative_position_of_node(const int nodes[][4], int corner1, int corner2, int square_width, int node) {
    int d1 = get_bfs_distance(nodes, corner1, node);
    int d2 = get_bfs_distance(nodes, corner2, node);

    int x = (d1 - d2 + 40) / 2;
    int y = (d1 + d2 - 40) / 2;
    return (Point){.x = x, .y = y};
}

int main() {
  int nodes[2027][4] = {0};
  int total_nodes = 0;

  load_nodes("input.txt", nodes, &total_nodes);

  int square_width = (int)sqrt(total_nodes);
  int steps_required_to_center = square_width / 2;

  int corner = find_corner(nodes, 0);
  int adjascent_corner = find_adjascent_corner(nodes, corner, square_width);
  int center = find_center(nodes, corner, steps_required_to_center, 0, 0);

  Point relative_position_of_node_1 = relative_position_of_node(nodes, corner, adjascent_corner, square_width, 1);
  printf("1: x: %i\n y: %i\n", relative_position_of_node_1.x, relative_position_of_node_1.y);

  // coordinates 47,30
  int d1 = get_bfs_distance(nodes, 1, 2026);
  printf("d1: %i\n", d1);

  // coordinates 29,59
  int d2 = get_bfs_distance(nodes, 2, 2026);
  printf("d2: %i\n", d2);

  // coordinates 56,35
  int d3 = get_bfs_distance(nodes, 3, 2026);
  printf("d3: %i\n", d3);

  /*
  int xs[] = {47, 29, 56, 41, 41};
  int ys[] = {30, 59, 35, 41, 0};
  int ds[] = {d1, d2, d3, dc1, dc2};
  Point p = triliterate(xs, ys, ds, 5);
  */

  //printf("x: %i, y: %i\n", p.x, p.y);

  return 0;
}
