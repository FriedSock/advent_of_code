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

int find_adjascent_corner(const int nodes[][4], int found_corner, int square_width) {
  int address = found_corner + 1;
  while(1) {
    int candidate = find_corner(nodes, address);
    if(get_bfs_distance(nodes, found_corner, candidate) == square_width) {
      return candidate;
    } else {
      address = candidate + 1;
    }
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

// (x, y) -> (y, 40 - x) -> (40 - x, 40 - y) -> (40 - y, x)
Point rotate_clockwise(Point point, int steps, int square_width) {
  int x, y;
  switch (steps) {
    case 0:
      x = point.x;
      y = point.y;
      break;
    case 1:
      x = point.y;
      y = square_width - point.x;
      break;
    case 2:
      x = square_width - point.x;
      y = square_width - point.y;
      break;
    case 3:
      x = square_width - point.y;
      y = point.x;
      break;
  }
  return (Point){.x = x, .y = y};
}

Point calculate_offset(Point point1, Point point2) {
  int x = point1.x - point2.x;
  int y = point1.y - point2.y;
  return (Point){.x = x, .y = y};
}

bool equal(Point point1, Point point2) {
  return (point1.x == point2.x) && (point1.y == point2.y);
};

Point find_true_offset(const int nodes[][4], int corner, int adjascent_corner, int square_width, Point point1, Point point2, Point point3, int* rotation_steps, bool* flip_corners) {
  Point offset;
  for(int flip_corners=0; flip_corners<2; flip_corners++) {
    if(flip_corners) {
      int temp = corner;
      corner = adjascent_corner;
      adjascent_corner = temp;
    }
    for(*rotation_steps=0; *rotation_steps<4; (*rotation_steps)++) {
      Point relative1 = relative_position_of_node(nodes, corner, adjascent_corner, square_width, 1);
      relative1 = rotate_clockwise(relative1, *rotation_steps, square_width);
      offset = calculate_offset(point1, relative1);

      Point relative2 = relative_position_of_node(nodes, corner, adjascent_corner, square_width, 2);
      relative2 = rotate_clockwise(relative2, *rotation_steps, square_width);
      if (!equal(calculate_offset(point2, relative2), offset)) {
        continue;
      }

      Point relative3 = relative_position_of_node(nodes, corner, adjascent_corner, square_width, 3);
      relative3 = rotate_clockwise(relative3, *rotation_steps, square_width);
      if (equal(calculate_offset(point3, relative3), offset)) {
        return offset;
      }
    }
  }
  assert(false);
}

int main() {
  int nodes[2027][4] = {0};
  int total_nodes = 0;

  load_nodes("input.txt", nodes, &total_nodes);

  // Square width is the maximum value of x or y using
  // 0-based indexing, hence the -1;
  int square_width = (int)sqrt(total_nodes) - 1;

  int corner = find_corner(nodes, 0);
  int adjascent_corner = find_adjascent_corner(nodes, corner, square_width);

  int rotation_steps;
  bool flip_corners;
  Point grid_offset = find_true_offset(
    nodes,
    corner,
    adjascent_corner,
    square_width,
    (Point){.x = 47, .y = 30},
    (Point){.x = 29, .y = 59},
    (Point){.x = 56, .y = 35},
    &rotation_steps,
    &flip_corners
  );

  if(flip_corners) {
    int temp = corner;
    corner = adjascent_corner;
    adjascent_corner = temp;
  }

  Point r2026 = relative_position_of_node(
    nodes,
    corner,
    adjascent_corner,
    square_width,
    2026
  );
  r2026 = rotate_clockwise(r2026, rotation_steps, square_width);

  int x = r2026.x + grid_offset.x;
  int y = r2026.y + grid_offset.y;

  printf("x: %i, y: %i\n", x, y);

  return 0;
}
