#include "aoc.h"

#include <inttypes.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const size_t MAX_REGIONS = 5;

typedef enum { PATH, CRYSTAL, ROBOT, SHELTER } Tile;

typedef struct {
	Tile** tiles;
	unsigned int width;
	unsigned int height;
} Region;

typedef struct {
	Region* regions;
	unsigned int num_regions;
} ParsingResult;

typedef struct {
	unsigned int first;
	unsigned int second;
} UintPair;

typedef struct {
	int y;
	int x;
	int dist;
} Node;

int dirY[] = { -1, 1, 0, 0 };
int dirX[] = { 0, 0, -1, 1 };

bool is_valid_tile(Region* region, int y, int x, bool* visited) {
	if (x < 0 || y < 0 || (unsigned int)x >= region->width || (unsigned int)y >= region->height) {
		return false;
	}
	if (region->tiles[y][x] == CRYSTAL || region->tiles[y][x] == ROBOT
		|| visited[y * region->width + x]) {
		return false;
	}
	return true;
}

void init_visited(bool* visited, size_t size) {
	for (size_t i = 0; i < size; i++) {
		visited[i] = false;
	}
}

int bfs(Region* region, Node start, Node target) {
	if (start.y < 0 || start.x < 0 || target.y < 0 || target.x < 0
		|| (unsigned int)start.y >= region->height || (unsigned int)start.x >= region->width
		|| (unsigned int)target.y >= region->height || (unsigned int)target.x >= region->width) {
		return -1;
	}
	if (region->tiles[start.y][start.x] == CRYSTAL || region->tiles[target.y][target.x] == CRYSTAL
		|| (region->tiles[target.y][target.x] == ROBOT
			&& (start.y != target.y || start.x != target.x))) {
		return -1;
	}
	if (start.y == target.y && start.x == target.x) {
		return 0;
	}

	size_t size = (size_t)region->height * region->width;
	bool* visited = malloc(size * sizeof(bool));
	Node* queue = malloc(size * sizeof(Node));
	init_visited(visited, size);

	size_t front = 0;
	size_t rear = 0;
	int distance = -1;

	visited[start.y * region->width + start.x] = true;
	start.dist = 0;
	queue[rear++] = start;

	while (front < rear) {
		Node curr = queue[front++];

		if (curr.y == target.y && curr.x == target.x) {
			distance = curr.dist;
			break;
		}

		for (int i = 0; i < 4; i++) {
			int nextY = curr.y + dirY[i];
			int nextX = curr.x + dirX[i];

			if (is_valid_tile(region, nextY, nextX, visited)) {
				visited[nextY * region->width + nextX] = true;
				Node nextNode = { nextY, nextX, curr.dist + 1 };
				queue[rear++] = nextNode;
			}
		}
	}

	free(visited);
	free(queue);
	return distance;
}

Node* find_tile_positions(const Region* region, Tile tile, size_t* count) {
	*count = 0;
	for (unsigned int y = 0; y < region->height; y++) {
		for (unsigned int x = 0; x < region->width; x++) {
			if (region->tiles[y][x] == tile) {
				(*count)++;
			}
		}
	}
	if (*count == 0) {
		return NULL;
	}
	Node* positions = malloc(*count * sizeof(Node));
	if (positions == NULL) {
		*count = 0;
		return NULL;
	}
	size_t index = 0;
	for (unsigned int y = 0; y < region->height; y++) {
		for (unsigned int x = 0; x < region->width; x++) {
			if (region->tiles[y][x] == tile) {
				positions[index++] = (Node) { y, x, 0 };
			}
		}
	}
	return positions;
}

Node* find_robot_positions(const Region* region, size_t* count) {
	return find_tile_positions(region, ROBOT, count);
}

Node* find_shelter_positions(const Region* region, size_t* count) {
	return find_tile_positions(region, SHELTER, count);
}

void print_region(const Region* region) {
	for (unsigned int i = 0; i < region->height; i++) {
		for (unsigned int j = 0; j < region->width; j++) {
			switch (region->tiles[i][j]) {
			case PATH:
				putchar('.');
				break;
			case CRYSTAL:
				putchar('#');
				break;
			case ROBOT:
				putchar('@');
				break;
			case SHELTER:
				putchar('S');
				break;
			}
		}
		putchar('\n');
	}
}

ParsingResult parse_input(char** input, int num_lines) {
	unsigned int num_regions = 0;
	UintPair region_lines[MAX_REGIONS];
	unsigned int last_region_start = 0;
	for (int i = 0; i < num_lines; i++) {
		if (strcmp(input[i], "") == 0) {
			region_lines[num_regions] = (UintPair) { last_region_start, i - 1 };
			num_regions++;
			last_region_start = i + 1;
			if (num_regions == MAX_REGIONS) {
				break;
			}
		}
	}
	region_lines[num_regions] = (UintPair) { last_region_start, num_lines - 1 };
	num_regions++;
	ParsingResult result = { malloc(num_regions * sizeof(Region)), num_regions };
	for (unsigned int n = 0; n < num_regions; n++) {
		unsigned int height = region_lines[n].second - region_lines[n].first + 1;
		unsigned int width = strlen(input[region_lines[n].first]);
		Region r = { malloc(height * sizeof(Tile*)), width, height };
		for (unsigned int i = region_lines[n].first; i <= region_lines[n].second; i++) {
			Tile* row = malloc(width * sizeof(Tile));
			for (unsigned int j = 0; j < width; j++) {
				switch (input[i][j]) {
				case '.':
					row[j] = PATH;
					break;
				case '#':
					row[j] = CRYSTAL;
					break;
				case '@':
					row[j] = ROBOT;
					break;
				case 'S':
					row[j] = SHELTER;
					break;
				default:
					fprintf(stderr, "invalid tile %c\n", input[i][j]);
					return result;
				}
			}
			r.tiles[i - region_lines[n].first] = row;
		}
		result.regions[n] = r;
	}
	return result;
}

typedef struct RobotState {
	struct RobotState* queue_next;
	struct RobotState* hash_next;
	int distance;
	int estimate;
	size_t heap_index;
	bool closed;
	size_t positions[];
} RobotState;

static size_t hash_positions(const size_t* positions, size_t count) {
	size_t hash = 5381;
	for (size_t i = 0; i < count; i++) {
		hash = hash * 33 + positions[i];
	}
	return hash;
}

static void free_robot_states(RobotState** buckets, size_t bucket_count) {
	for (size_t b = 0; b < bucket_count; b++) {
		RobotState* entry = buckets[b];
		while (entry != NULL) {
			RobotState* following = entry->hash_next;
			free(entry);
			entry = following;
		}
	}
	free(buckets);
}

int robot_configuration_bfs(const Region* region) {
	size_t num_robots = 0;
	size_t num_shelters = 0;
	for (unsigned int y = 0; y < region->height; y++) {
		for (unsigned int x = 0; x < region->width; x++) {
			num_robots += region->tiles[y][x] == ROBOT;
			num_shelters += region->tiles[y][x] == SHELTER;
		}
	}
	if (num_robots == 0) {
		return 0;
	}
	if (num_shelters < num_robots) {
		return -1;
	}

	size_t bucket_count = 1024;
	RobotState** buckets = calloc(bucket_count, sizeof(*buckets));
	size_t* next = malloc(num_robots * sizeof(*next));
	RobotState* initial = malloc(sizeof(*initial) + num_robots * sizeof(size_t));
	if (buckets == NULL || next == NULL || initial == NULL) {
		free(buckets);
		free(next);
		free(initial);
		return -2;
	}
	size_t n = 0;
	for (unsigned int y = 0; y < region->height; y++) {
		for (unsigned int x = 0; x < region->width; x++) {
			if (region->tiles[y][x] == ROBOT) {
				initial->positions[n++] = (size_t)y * region->width + x;
			}
		}
	}
	initial->distance = 0;
	initial->queue_next = NULL;
	size_t bucket = hash_positions(initial->positions, num_robots) % bucket_count;
	initial->hash_next = buckets[bucket];
	buckets[bucket] = initial;
	RobotState* head = initial;
	RobotState* tail = initial;
	size_t state_count = 1;
	int result = -1;

	while (head != NULL) {
		RobotState* current = head;
		head = head->queue_next;
		if (head == NULL) {
			tail = NULL;
		}
		bool goal = true;
		for (size_t r = 0; r < num_robots; r++) {
			size_t pos = current->positions[r];
			if (region->tiles[pos / region->width][pos % region->width] != SHELTER) {
				goal = false;
				break;
			}
		}
		if (goal) {
			result = current->distance;
			break;
		}

		for (size_t r = 0; r < num_robots; r++) {
			size_t pos = current->positions[r];
			int y = (int)(pos / region->width);
			int x = (int)(pos % region->width);
			for (int d = 0; d < 4; d++) {
				int ny = y + dirY[d];
				int nx = x + dirX[d];
				if (ny < 0 || nx < 0 || (unsigned int)ny >= region->height
					|| (unsigned int)nx >= region->width || region->tiles[ny][nx] == CRYSTAL) {
					continue;
				}
				size_t dest = (size_t)ny * region->width + (size_t)nx;
				bool occupied = false;
				for (size_t j = 0; j < num_robots; j++) {
					if (current->positions[j] == dest) {
						occupied = true;
						break;
					}
				}
				if (occupied) {
					continue;
				}
				memcpy(next, current->positions, num_robots * sizeof(*next));
				next[r] = dest;
				for (size_t j = r; j > 0 && next[j] < next[j - 1]; j--) {
					size_t tmp = next[j];
					next[j] = next[j - 1];
					next[j - 1] = tmp;
				}
				for (size_t j = r; j + 1 < num_robots && next[j] > next[j + 1]; j++) {
					size_t tmp = next[j];
					next[j] = next[j + 1];
					next[j + 1] = tmp;
				}
				bucket = hash_positions(next, num_robots) % bucket_count;
				RobotState* found = buckets[bucket];
				while (found != NULL
					&& memcmp(found->positions, next, num_robots * sizeof(*next)) != 0) {
					found = found->hash_next;
				}
				if (found != NULL) {
					continue;
				}
				RobotState* state = malloc(sizeof(*state) + num_robots * sizeof(*next));
				if (state == NULL) {
					free_robot_states(buckets, bucket_count);
					free(next);
					return -2;
				}
				memcpy(state->positions, next, num_robots * sizeof(*next));
				state->distance = current->distance + 1;
				state->queue_next = NULL;
				state->hash_next = buckets[bucket];
				buckets[bucket] = state;
				if (tail == NULL) {
					head = state;
				} else {
					tail->queue_next = state;
				}
				tail = state;
				state_count++;
				if (state_count > bucket_count * 2) {
					size_t new_count = bucket_count * 2;
					RobotState** new_buckets = calloc(new_count, sizeof(*new_buckets));
					if (new_buckets == NULL) {
						free_robot_states(buckets, bucket_count);
						free(next);
						return -2;
					}
					for (size_t b = 0; b < bucket_count; b++) {
						RobotState* entry = buckets[b];
						while (entry != NULL) {
							RobotState* following = entry->hash_next;
							size_t index = hash_positions(entry->positions, num_robots) % new_count;
							entry->hash_next = new_buckets[index];
							new_buckets[index] = entry;
							entry = following;
						}
					}
					free(buckets);
					buckets = new_buckets;
					bucket_count = new_count;
				}
			}
		}
	}

	free_robot_states(buckets, bucket_count);
	free(next);
	return result;
}

typedef struct {
	int to;
	int next;
	int capacity;
	int cost;
} FlowEdge;

typedef struct {
	int* head;
	FlowEdge* edges;
	int edge_count;
	int edge_capacity;
} FlowGraph;

static bool add_flow_edge(FlowGraph* graph, int from, int to, int capacity, int cost) {
	if (graph->edge_count + 2 > graph->edge_capacity) {
		int capacity_new = graph->edge_capacity == 0 ? 64 : graph->edge_capacity * 2;
		FlowEdge* edges = realloc(graph->edges, (size_t)capacity_new * sizeof(*edges));
		if (edges == NULL) {
			return false;
		}
		graph->edges = edges;
		graph->edge_capacity = capacity_new;
	}
	int edge = graph->edge_count;
	graph->edges[edge] = (FlowEdge) { to, graph->head[from], capacity, cost };
	graph->head[from] = edge;
	graph->edges[edge + 1] = (FlowEdge) { from, graph->head[to], 0, -cost };
	graph->head[to] = edge + 1;
	graph->edge_count += 2;
	return true;
}

static int minimum_robot_moves(const Region* region) {
	size_t tile_count = (size_t)region->width * region->height;
	if (tile_count > (size_t)INT_MAX - 2) {
		return -2;
	}
	int vertices = (int)tile_count + 2;
	int source = vertices - 2;
	int sink = vertices - 1;
	int robots = 0;
	int shelters = 0;
	for (unsigned int y = 0; y < region->height; y++) {
		for (unsigned int x = 0; x < region->width; x++) {
			robots += region->tiles[y][x] == ROBOT;
			shelters += region->tiles[y][x] == SHELTER;
		}
	}
	if (robots == 0) {
		return 0;
	}
	if (shelters < robots) {
		return -1;
	}

	FlowGraph graph = { 0 };
	graph.head = malloc((size_t)vertices * sizeof(*graph.head));
	int* distance = malloc((size_t)vertices * sizeof(*distance));
	int* previous = malloc((size_t)vertices * sizeof(*previous));
	int* queue = malloc((size_t)vertices * sizeof(*queue));
	bool* queued = calloc((size_t)vertices, sizeof(*queued));
	int result = -2;
	if (graph.head == NULL || distance == NULL || previous == NULL || queue == NULL
		|| queued == NULL) {
		free(graph.head);
		free(distance);
		free(previous);
		free(queue);
		free(queued);
		return result;
	}
	for (int i = 0; i < vertices; i++) {
		graph.head[i] = -1;
	}

	bool built = true;
	for (unsigned int y = 0; y < region->height && built; y++) {
		for (unsigned int x = 0; x < region->width && built; x++) {
			Tile tile = region->tiles[y][x];
			if (tile == CRYSTAL) {
				continue;
			}
			int from = (int)((size_t)y * region->width + x);
			if (tile == ROBOT) {
				built = add_flow_edge(&graph, source, from, 1, 0);
			} else if (tile == SHELTER) {
				built = add_flow_edge(&graph, from, sink, 1, 0);
			}
			for (int d = 0; d < 4 && built; d++) {
				int ny = (int)y + dirY[d];
				int nx = (int)x + dirX[d];
				if (ny >= 0 && nx >= 0 && (unsigned int)ny < region->height
					&& (unsigned int)nx < region->width && region->tiles[ny][nx] != CRYSTAL) {
					int to = (int)((size_t)ny * region->width + (size_t)nx);
					built = add_flow_edge(&graph, from, to, robots, 1);
				}
			}
		}
	}
	if (built) {
		result = 0;
		for (int flow = 0; flow < robots; flow++) {
			for (int i = 0; i < vertices; i++) {
				distance[i] = INT_MAX;
				previous[i] = -1;
				queued[i] = false;
			}
			// SPFA handles negative-cost reverse edges in the residual graph.
			int front = 0;
			int rear = 0;
			int count = 0;
			distance[source] = 0;
			queue[rear] = source;
			rear = (rear + 1) % vertices;
			count++;
			queued[source] = true;
			while (count > 0) {
				int from = queue[front];
				front = (front + 1) % vertices;
				count--;
				queued[from] = false;
				for (int e = graph.head[from]; e != -1; e = graph.edges[e].next) {
					FlowEdge* edge = &graph.edges[e];
					if (edge->capacity == 0 || distance[edge->to] <= distance[from] + edge->cost) {
						continue;
					}
					distance[edge->to] = distance[from] + edge->cost;
					previous[edge->to] = e;
					if (!queued[edge->to]) {
						queue[rear] = edge->to;
						rear = (rear + 1) % vertices;
						count++;
						queued[edge->to] = true;
					}
				}
			}
			if (previous[sink] == -1) {
				result = -1;
				break;
			}
			result += distance[sink];
			for (int vertex = sink; vertex != source;) {
				int edge = previous[vertex];
				graph.edges[edge].capacity--;
				graph.edges[edge ^ 1].capacity++;
				vertex = graph.edges[edge ^ 1].to;
			}
		}
	}
	free(graph.head);
	free(graph.edges);
	free(distance);
	free(previous);
	free(queue);
	free(queued);
	return result;
}

int64_t run_part_1(char** lines, size_t line_count) {
	ParsingResult parsed_input = parse_input(lines, line_count);
	printf("Found %d regions\n", parsed_input.num_regions);
	for (unsigned int i = 0; i < parsed_input.num_regions; i++) {
		if (i > 0) {
			putchar('\n');
		}
		print_region(&parsed_input.regions[i]);
	}

	int64_t total_distance = 1;
	for (unsigned int i = 0; i < parsed_input.num_regions; i++) {
		printf("finding distances for region %d\n", i);
		int reg_distance = minimum_robot_moves(&parsed_input.regions[i]);

		if (reg_distance < 0) {
			fprintf(stderr,
				reg_distance == -2 ? "allocation failed for region %u\n"
								   : "no solution for region %u\n",
				i);
			return -1;
		}

		total_distance *= reg_distance;
	}
	return total_distance;
}

static int compare_positions(const void* a, const void* b) {
	size_t left = *(const size_t*)a;
	size_t right = *(const size_t*)b;
	return (left > right) - (left < right);
}

static void broadcast_move(
	const Region* region, const size_t* positions, size_t* next, size_t count, int direction) {
	bool reverse = direction == 1 || direction == 3;
	for (size_t step = 0; step < count; step++) {
		size_t i = reverse ? count - 1 - step : step;
		size_t pos = positions[i];
		int y = (int)(pos / region->width) + dirY[direction];
		int x = (int)(pos % region->width) + dirX[direction];
		next[i] = pos;
		if (y < 0 || x < 0 || (unsigned int)y >= region->height || (unsigned int)x >= region->width
			|| region->tiles[y][x] == CRYSTAL) {
			continue;
		}
		size_t destination = (size_t)y * region->width + (size_t)x;
		bool occupied = false;
		for (size_t j = 0; j < step; j++) {
			size_t processed = reverse ? count - 1 - j : j;
			if (next[processed] == destination) {
				occupied = true;
				break;
			}
		}
		if (!occupied) {
			next[i] = destination;
		}
	}
	qsort(next, count, sizeof(*next), compare_positions);
}

typedef struct {
	RobotState** states;
	size_t count;
	size_t capacity;
} StateHeap;

static bool state_before(const RobotState* a, const RobotState* b) {
	int64_t af = (int64_t)a->distance + a->estimate;
	int64_t bf = (int64_t)b->distance + b->estimate;
	return af < bf || (af == bf && a->distance > b->distance);
}

static void heap_swap(StateHeap* heap, size_t a, size_t b) {
	RobotState* tmp = heap->states[a];
	heap->states[a] = heap->states[b];
	heap->states[b] = tmp;
	heap->states[a]->heap_index = a;
	heap->states[b]->heap_index = b;
}

static void heap_up(StateHeap* heap, size_t index) {
	while (index > 0) {
		size_t parent = (index - 1) / 2;
		if (!state_before(heap->states[index], heap->states[parent])) {
			break;
		}
		heap_swap(heap, index, parent);
		index = parent;
	}
}

static bool heap_push(StateHeap* heap, RobotState* state) {
	if (heap->count == heap->capacity) {
		size_t capacity = heap->capacity == 0 ? 1024 : heap->capacity * 2;
		RobotState** states = realloc(heap->states, capacity * sizeof(*states));
		if (states == NULL) {
			return false;
		}
		heap->states = states;
		heap->capacity = capacity;
	}
	state->heap_index = heap->count;
	heap->states[heap->count++] = state;
	heap_up(heap, state->heap_index);
	return true;
}

static RobotState* heap_pop(StateHeap* heap) {
	RobotState* result = heap->states[0];
	heap->count--;
	if (heap->count > 0) {
		heap->states[0] = heap->states[heap->count];
		heap->states[0]->heap_index = 0;
		size_t i = 0;
		while (i * 2 + 1 < heap->count) {
			size_t child = i * 2 + 1;
			if (child + 1 < heap->count
				&& state_before(heap->states[child + 1], heap->states[child])) {
				child++;
			}
			if (!state_before(heap->states[child], heap->states[i])) {
				break;
			}
			heap_swap(heap, i, child);
			i = child;
		}
	}
	return result;
}

static int* nearest_shelter_distances(const Region* region) {
	size_t tiles = (size_t)region->width * region->height;
	int* distances = malloc(tiles * sizeof(*distances));
	size_t* queue = malloc(tiles * sizeof(*queue));
	if (distances == NULL || queue == NULL) {
		free(distances);
		free(queue);
		return NULL;
	}
	size_t head = 0;
	size_t tail = 0;
	for (size_t pos = 0; pos < tiles; pos++) {
		if (region->tiles[pos / region->width][pos % region->width] == SHELTER) {
			distances[pos] = 0;
			queue[tail++] = pos;
		} else {
			distances[pos] = -1;
		}
	}
	while (head < tail) {
		size_t pos = queue[head++];
		int y = (int)(pos / region->width);
		int x = (int)(pos % region->width);
		for (int d = 0; d < 4; d++) {
			int ny = y + dirY[d];
			int nx = x + dirX[d];
			if (ny < 0 || nx < 0 || (unsigned int)ny >= region->height
				|| (unsigned int)nx >= region->width || region->tiles[ny][nx] == CRYSTAL) {
				continue;
			}
			size_t neighbour = (size_t)ny * region->width + (size_t)nx;
			if (distances[neighbour] < 0) {
				distances[neighbour] = distances[pos] + 1;
				queue[tail++] = neighbour;
			}
		}
	}
	free(queue);
	return distances;
}

static int broadcast_estimate(const size_t* positions, size_t count, const int* distances) {
	int result = 0;
	for (size_t i = 0; i < count; i++) {
		int distance = distances[positions[i]];
		if (distance < 0) {
			return -1;
		}
		if (distance > result) {
			result = distance;
		}
	}
	return result;
}

static int minimum_broadcasts(const Region* region) {
	size_t robots = 0;
	size_t shelters = 0;
	for (unsigned int y = 0; y < region->height; y++) {
		for (unsigned int x = 0; x < region->width; x++) {
			robots += region->tiles[y][x] == ROBOT;
			shelters += region->tiles[y][x] == SHELTER;
		}
	}
	if (robots == 0) {
		return 0;
	}
	if (shelters < robots) {
		return -1;
	}

	size_t bucket_count = 1024;
	size_t state_count = 1;
	RobotState** buckets = calloc(bucket_count, sizeof(*buckets));
	size_t* next = malloc(robots * sizeof(*next));
	RobotState* initial = malloc(sizeof(*initial) + robots * sizeof(*next));
	int* distances = nearest_shelter_distances(region);
	StateHeap heap = { 0 };
	if (buckets == NULL || next == NULL || initial == NULL || distances == NULL) {
		free(buckets);
		free(next);
		free(initial);
		free(distances);
		return -2;
	}
	size_t n = 0;
	for (unsigned int y = 0; y < region->height; y++) {
		for (unsigned int x = 0; x < region->width; x++) {
			if (region->tiles[y][x] == ROBOT) {
				initial->positions[n++] = (size_t)y * region->width + x;
			}
		}
	}
	initial->distance = 0;
	initial->estimate = broadcast_estimate(initial->positions, robots, distances);
	initial->closed = false;
	if (initial->estimate < 0 || !heap_push(&heap, initial)) {
		int result = initial->estimate < 0 ? -1 : -2;
		free(initial);
		free(buckets);
		free(next);
		free(distances);
		free(heap.states);
		return result;
	}
	size_t bucket = hash_positions(initial->positions, robots) % bucket_count;
	initial->hash_next = buckets[bucket];
	buckets[bucket] = initial;
	int result = -1;
	while (heap.count > 0) {
		RobotState* current = heap_pop(&heap);
		current->closed = true;
		bool goal = true;
		for (size_t r = 0; r < robots; r++) {
			size_t pos = current->positions[r];
			if (region->tiles[pos / region->width][pos % region->width] != SHELTER) {
				goal = false;
				break;
			}
		}
		if (goal) {
			result = current->distance;
			break;
		}
		for (int direction = 0; direction < 4; direction++) {
			broadcast_move(region, current->positions, next, robots, direction);
			bucket = hash_positions(next, robots) % bucket_count;
			RobotState* found = buckets[bucket];
			while (found != NULL && memcmp(found->positions, next, robots * sizeof(*next)) != 0) {
				found = found->hash_next;
			}
			if (found != NULL) {
				if (!found->closed && current->distance + 1 < found->distance) {
					found->distance = current->distance + 1;
					heap_up(&heap, found->heap_index);
				}
				continue;
			}
			RobotState* state = malloc(sizeof(*state) + robots * sizeof(*next));
			if (state == NULL) {
				free_robot_states(buckets, bucket_count);
				free(next);
				free(distances);
				free(heap.states);
				return -2;
			}
			memcpy(state->positions, next, robots * sizeof(*next));
			state->distance = current->distance + 1;
			state->estimate = broadcast_estimate(next, robots, distances);
			state->closed = false;
			state->hash_next = buckets[bucket];
			buckets[bucket] = state;
			if (!heap_push(&heap, state)) {
				free_robot_states(buckets, bucket_count);
				free(next);
				free(distances);
				free(heap.states);
				return -2;
			}
			state_count++;
			if (state_count > bucket_count * 2) {
				size_t new_count = bucket_count * 2;
				RobotState** new_buckets = calloc(new_count, sizeof(*new_buckets));
				if (new_buckets == NULL) {
					free_robot_states(buckets, bucket_count);
					free(next);
					free(distances);
					free(heap.states);
					return -2;
				}
				for (size_t b = 0; b < bucket_count; b++) {
					RobotState* entry = buckets[b];
					while (entry != NULL) {
						RobotState* following = entry->hash_next;
						size_t index = hash_positions(entry->positions, robots) % new_count;
						entry->hash_next = new_buckets[index];
						new_buckets[index] = entry;
						entry = following;
					}
				}
				free(buckets);
				buckets = new_buckets;
				bucket_count = new_count;
			}
		}
	}
	free_robot_states(buckets, bucket_count);
	free(next);
	free(distances);
	free(heap.states);
	return result;
}

int64_t run_part_2(char** lines, size_t line_count) {
	ParsingResult parsed = parse_input(lines, line_count);
	int64_t total = 1;
	for (unsigned int i = 0; i < parsed.num_regions; i++) {
		int instructions = minimum_broadcasts(&parsed.regions[i]);
		if (instructions < 0) {
			fprintf(stderr,
				instructions == -2 ? "allocation failed for region %u\n"
								   : "no solution for region %u\n",
				i + 1);
			total = -1;
			break;
		}
		printf("Region %u: %d instructions\n", i + 1, instructions);
		if (instructions != 0 && total > INT64_MAX / instructions) {
			fprintf(stderr, "part 2 result exceeds 64-bit range\n");
			total = -1;
			break;
		}
		total *= instructions;
	}
	for (unsigned int i = 0; i < parsed.num_regions; i++) {
		for (unsigned int y = 0; y < parsed.regions[i].height; y++) {
			free(parsed.regions[i].tiles[y]);
		}
		free(parsed.regions[i].tiles);
	}
	free(parsed.regions);
	return total;
}

int main(int argc, char** argv) {
	AOC_ARGUMENTS arguments;
	arguments.file_path = NULL;
	arguments.run_part_1 = false;
	arguments.run_part_2 = false;

	if (AOC_READ_ARGUMENTS(argc, argv, &arguments) > 0) {
		fprintf(stderr, "error reading arguments\n");
		return 2;
	}
	char* input = AOC_READ_FILE(arguments.file_path);

	if (input == NULL) {
		return 1;
	}
	size_t count = 0;
	char** lines = AOC_SPLIT_LINES(input, &count);

	if (arguments.run_part_1) {
		int64_t result_part_1 = run_part_1(lines, count);
		printf("Part 1: %" PRId64 "\n", result_part_1);
	}
	if (arguments.run_part_2) {
		int64_t result_part_2 = run_part_2(lines, count);
		printf("Part 2: %" PRId64 "\n", result_part_2);
	}

	free(input);
	return 0;
}
