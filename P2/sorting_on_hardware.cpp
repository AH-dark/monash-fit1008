#include <climits>
#include <cstdlib>
#include <iostream>
#include <string>

struct Post {
  std::string username;
  std::string type; // will be either "photo" or "video"
  int likes;
  int comments;
  int length_in_seconds; // only applies if it is a video
  int posted_timestamp;  // smaller timestamp means earlier
};

// How many times we touched the posts array. Loop counters and indexes are not
// counted here, because we are allowed 10 free variables.
int reads = 0;
int writes = 0;
int stores = 0;

// The algorithm we picked last time, so the tests can print it.
std::string chosen_plan = "";

// True when a should be placed before b.
bool comes_before(const Post &a, const Post &b) {
  if (a.likes != b.likes) {
    return a.likes > b.likes; // more likes first
  }
  return a.posted_timestamp < b.posted_timestamp; // if tied, earlier post first
}

// Every read of the array goes through here, so nothing is forgotten.
Post read_post(const Post posts[], int i) {
  reads = reads + 1;
  return posts[i];
}

// Every write into the array goes through here.
void write_post(Post posts[], int i, const Post &value) {
  writes = writes + 1;
  posts[i] = value;
}

// Count how many neighbours are in the wrong order.
// 0 means the array is already sorted.
// We remember the previous post, so each post is only read once.
int count_disorder(const Post posts[], int n) {
  stores = stores + 2; // previous, current

  Post previous = read_post(posts, 0);
  int disorder = 0;

  for (int i = 1; i < n; i++) {
    Post current = read_post(posts, i);
    if (comes_before(current, previous)) {
      disorder = disorder + 1;
    }
    previous = current;
  }

  return disorder;
}

// Selection Sort: it reads everything that is left on every pass, but it writes
// at most twice per pass. Good when writing is expensive.
void selection_sort(Post posts[], int n) {
  stores = stores + 3; // original, best_post, current

  for (int i = 0; i < n - 1; i++) {
    Post original = read_post(posts, i);
    Post best_post = original;
    int best = i;

    for (int j = i + 1; j < n; j++) {
      Post current = read_post(posts, j);
      if (comes_before(current, best_post)) {
        best_post = current;
        best = j;
      }
    }

    // No need to swap a post with itself.
    if (best != i) {
      write_post(posts, i, best_post);
      write_post(posts, best, original);
    }
  }
}

// Insertion Sort: it only moves the posts that are in the wrong place, and
// moving one post costs 1 write instead of the 2 writes a swap needs.
void insertion_sort(Post posts[], int n) {
  stores = stores + 2; // key, current

  for (int i = 1; i < n; i++) {
    Post key = read_post(posts, i);
    int j = i - 1;
    bool moved = false;

    while (j >= 0) {
      Post current = read_post(posts, j);
      if (!comes_before(key, current)) {
        break; // everything on the left is already fine
      }
      write_post(posts, j + 1, current);
      j = j - 1;
      moved = true;
    }

    // No need to write the key back if it never moved.
    if (moved) {
      write_post(posts, j + 1, key);
    }
  }
}

// Bubble Sort: it stops as soon as a pass makes no swap, so an almost sorted
// array is very cheap. But every wrong pair costs 2 writes.
void bubble_sort(Post posts[], int n) {
  stores = stores + 2; // left, right

  for (int end = n - 1; end > 0; end--) {
    bool swapped = false;
    Post left = read_post(posts, 0);

    for (int j = 0; j < end; j++) {
      Post right = read_post(posts, j + 1);

      if (comes_before(right, left)) {
        write_post(posts, j, right);
        write_post(posts, j + 1, left);
        swapped = true;
        // left is now the post sitting at j + 1, so we keep using it
      } else {
        left = right;
      }
    }

    if (!swapped) {
      break; // nothing moved, so the array is sorted
    }
  }
}

// Guess how much each algorithm would cost, and return the cheapest one.
// 1 = Selection Sort, 2 = Insertion Sort, 3 = Bubble Sort.
int choose_algorithm(int n, int disorder, int mem_write_cost, int mem_read_cost,
                     int mem_store_cost) {
  // How messy the array is: 0 = sorted, 1 = completely backwards.
  double messiness = 1.0 * disorder / (n - 1);

  // Every pair of posts, and how many of them we expect to be the wrong way.
  double pairs = 1.0 * n * (n - 1) / 2;
  double wrong_pairs = messiness * pairs;

  double selection_reads = pairs + n;
  double selection_writes = 2 * n;
  double selection_cost =
      selection_reads * mem_read_cost + selection_writes * mem_write_cost + 3 * mem_store_cost;

  double insertion_reads = wrong_pairs + 2 * n;
  double insertion_writes = wrong_pairs + n;
  double insertion_cost =
      insertion_reads * mem_read_cost + insertion_writes * mem_write_cost + 2 * mem_store_cost;

  // A messier array needs more passes before Bubble Sort can stop.
  double passes = messiness * n + 1;
  double bubble_reads = passes * n;
  double bubble_writes = 2 * wrong_pairs;
  double bubble_cost =
      bubble_reads * mem_read_cost + bubble_writes * mem_write_cost + 2 * mem_store_cost;

  if (selection_cost <= insertion_cost && selection_cost <= bubble_cost) {
    return 1;
  }
  if (insertion_cost <= bubble_cost) {
    return 2;
  }
  return 3;
}

int sort_posts(Post posts[], int n, int mem_write_cost, int mem_read_cost, int mem_store_cost) {
  reads = 0;
  writes = 0;
  stores = 0;
  chosen_plan = "nothing to do";

  if (n <= 1) {
    return 0;
  }

  int disorder = count_disorder(posts, n);

  if (disorder == 0) {
    // The scan proved every neighbour is already in the right order.
    chosen_plan = "already sorted, only scanned";
  } else {
    int plan = choose_algorithm(n, disorder, mem_write_cost, mem_read_cost, mem_store_cost);

    if (plan == 1) {
      chosen_plan = "Selection Sort";
      selection_sort(posts, n);
    } else if (plan == 2) {
      chosen_plan = "Insertion Sort";
      insertion_sort(posts, n);
    } else {
      chosen_plan = "Bubble Sort";
      bubble_sort(posts, n);
    }
  }

  // A double holds the bill past the int range, so it can be capped below
  // instead of silently wrapping around to a negative number.
  double total =
      1.0 * reads * mem_read_cost + 1.0 * writes * mem_write_cost + 1.0 * stores * mem_store_cost;

  // The function has to return an int, so a very big bill is capped.
  if (total > INT_MAX) {
    return INT_MAX;
  }
  return (int)total;
}

// ---------------- Test program ----------------

bool posts_are_sorted(const Post posts[], int n) {
  for (int i = 1; i < n; i++) {
    if (comes_before(posts[i], posts[i - 1])) {
      return false;
    }
  }
  return true;
}

void print_order(const Post posts[], int n) {
  for (int i = 0; i < n; i++) {
    std::cout << posts[i].username << "(" << posts[i].likes << ", t=" << posts[i].posted_timestamp
              << ")";
    if (i < n - 1) {
      std::cout << " -> ";
    }
  }
  std::cout << "\n";
}

void run_test(std::string name, Post posts[], int n, int write_cost, int read_cost,
              int store_cost) {
  std::cout << "\n[TEST] " << name << "\n";
  std::cout << "n = " << n << ", write = " << write_cost << ", read = " << read_cost
            << ", store = " << store_cost << "\n";

  bool small = (n <= 10); // big arrays are too long to print

  if (small) {
    std::cout << "Before: ";
    print_order(posts, n);
  }

  int cost = sort_posts(posts, n, write_cost, read_cost, store_cost);

  if (small) {
    std::cout << "After : ";
    print_order(posts, n);
  }

  std::cout << "Chosen plan: " << chosen_plan << "\n";
  std::cout << "Estimated cost: " << cost << "\n";
  if (posts_are_sorted(posts, n)) {
    std::cout << "Result: PASS\n";
  } else {
    std::cout << "Result: FAIL\n";
  }
}

int main() {
  Post already_sorted[] = {
      {"A", "photo", 50, 4, 0, 100},
      {"B", "video", 50, 2, 12, 120},
      {"C", "photo", 30, 8, 0, 90},
      {"D", "photo", 10, 1, 0, 150},
  };

  Post reverse_order[] = {
      {"A", "photo", 1, 0, 0, 100}, {"B", "photo", 2, 0, 0, 90},  {"C", "video", 3, 0, 8, 80},
      {"D", "photo", 4, 0, 0, 70},  {"E", "video", 5, 0, 15, 60},
  };

  Post tied_likes[] = {
      {"Late", "photo", 100, 2, 0, 500},  {"Low", "video", 20, 1, 5, 100},
      {"Early", "photo", 100, 7, 0, 200}, {"Middle", "video", 100, 3, 20, 350},
      {"High", "photo", 150, 9, 0, 700},
  };

  Post mixed_read_expensive[] = {
      {"P1", "photo", 40, 0, 0, 300},  {"P2", "video", 95, 0, 10, 500},
      {"P3", "photo", 40, 0, 0, 100},  {"P4", "photo", 10, 0, 0, 200},
      {"P5", "video", 75, 0, 30, 250}, {"P6", "photo", 95, 0, 0, 150},
      {"P7", "photo", 60, 0, 0, 400},  {"P8", "video", 10, 0, 7, 50},
  };

  Post mixed_write_expensive[] = {
      {"P1", "photo", 40, 0, 0, 300},  {"P2", "video", 95, 0, 10, 500},
      {"P3", "photo", 40, 0, 0, 100},  {"P4", "photo", 10, 0, 0, 200},
      {"P5", "video", 75, 0, 30, 250}, {"P6", "photo", 95, 0, 0, 150},
      {"P7", "photo", 60, 0, 0, 400},  {"P8", "video", 10, 0, 7, 50},
  };

  // Sorted except for one pair, so stopping early really helps.
  Post nearly_sorted[] = {
      {"N1", "photo", 90, 0, 0, 10}, {"N2", "photo", 80, 0, 0, 20}, {"N3", "photo", 70, 0, 0, 30},
      {"N4", "photo", 50, 0, 0, 50}, {"N5", "photo", 60, 0, 0, 40}, {"N6", "photo", 40, 0, 0, 60},
      {"N7", "photo", 30, 0, 0, 70}, {"N8", "photo", 20, 0, 0, 80},
  };

  Post all_same[] = {
      {"S1", "photo", 25, 0, 0, 70},
      {"S2", "photo", 25, 0, 0, 70},
      {"S3", "photo", 25, 0, 0, 70},
  };

  Post one_post[] = {
      {"Only", "photo", 42, 0, 0, 123},
  };

  run_test("Already sorted, likes tied so timestamp decides", already_sorted, 4, 15, 5, 1);
  run_test("Backwards order", reverse_order, 5, 1, 1, 1);
  run_test("Equal likes need the timestamp rule", tied_likes, 5, 4, 3, 2);
  run_test("Mixed posts, reading is expensive", mixed_read_expensive, 8, 1, 12, 1);
  run_test("Same mixed posts, writing is expensive", mixed_write_expensive, 8, 15, 2, 1);
  run_test("Almost sorted, reading is expensive", nearly_sorted, 8, 1, 20, 1);
  run_test("Every post is the same", all_same, 3, 5, 5, 5);
  run_test("Only one post", one_post, 1, 5, 5, 5);

  // A bigger test: the same 200 random posts on three different machines.
  int write_costs[3] = {20, 1, 5};
  int read_costs[3] = {1, 20, 5};
  int store_costs[3] = {1, 1, 5};
  std::string machine_names[3] = {"200 random posts, writing is expensive",
                                  "200 random posts, reading is expensive",
                                  "200 random posts, everything costs the same"};

  for (int m = 0; m < 3; m++) {
    Post big[200];
    srand(1); // same random posts on every machine

    for (int i = 0; i < 200; i++) {
      big[i].username = "U" + std::to_string(i);
      big[i].type = "photo";
      big[i].likes = rand() % 40; // small range, so lots of tied likes
      big[i].comments = rand() % 100;
      big[i].length_in_seconds = 0;
      big[i].posted_timestamp = rand() % 10000;
    }

    run_test(machine_names[m], big, 200, write_costs[m], read_costs[m], store_costs[m]);
  }

  std::cout << "\nAll tests completed.\n";
  return 0;
}
