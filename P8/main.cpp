#include <iostream>
#include <string>

#include "structures.h"

using namespace std;

// One BST and one Max Heap already created for you in the global scope.
// These can be used in all of the functions below.
BinarySearchTree bst;
MaxHeap heap;

void add_post(Post *post) {
  // The heap holds every post the user has not been shown yet, ordered by likes,
  // so the next trending post is always the one at the top.
  heap.add(post);
}

// Returns the BST node that belongs to this username, or nullptr if the user has
// no trending post yet. The BST's own search returns the Post, but recording a
// trending post needs the node itself so its stored pointer can be replaced.
Node *find_user_node(Node *current_node, string username) {
  if (current_node == nullptr) {
    return nullptr;
  }
  if (current_node->key == username) {
    return current_node;
  }

  if (username > current_node->key) {
    return find_user_node(current_node->right, username);
  }
  return find_user_node(current_node->left, username);
}

void print_trending(int k) {
  for (int i = 0; i < k; i++) {
    // Taking the post out of the heap is what makes it "seen": it can never be
    // handed out a second time.
    Post *post = heap.extract_max();
    if (post == nullptr) {
      // Nothing left that the user has not already been shown.
      return;
    }

    cout << "Trending post by " << post->username << " with " << post->likes << " likes." << endl;

    // Keep the best trending post of this user in the BST. A post shown later can
    // still have more likes, because it may have been uploaded after the earlier
    // ones were printed.
    Node *user_node = find_user_node(bst.root, post->username);
    if (user_node == nullptr) {
      bst.insert(post->username, post);
    } else if (post->likes > user_node->post->likes) {
      user_node->post = post;
    }
  }
}

Post *best_trending_of_user(string username) {
  // The BST only ever holds posts that print_trending has already printed.
  return bst.search(username);
}

// Height measured in edges, so a single node has height 0 and an empty tree
// has height -1.
int height_of(Node *current_node) {
  if (current_node == nullptr) {
    return -1;
  }

  int left_height = height_of(current_node->left);
  int right_height = height_of(current_node->right);

  if (left_height > right_height) {
    return left_height + 1;
  }
  return right_height + 1;
}

bool is_system_efficient(BinarySearchTree *system_bst) {
  int height = height_of(system_bst->root);
  int limit = 5 * system_bst->size;

  // Build 2^height by doubling. The loop stops as soon as the next doubling would
  // pass the limit, so the power can never overflow on a very tall tree.
  int power = 1;
  for (int i = 0; i < height; i++) {
    if (power > limit / 2) {
      return false;
    }
    power = power * 2;
  }

  return power <= limit;
}

void test_is_system_efficient() {
  /* SAMPLE TEST */
  // Create a new BST
  BinarySearchTree test_bst;
  // Add a bunch of keys that will form a line, to make sure the tree is very unbalanced
  test_bst.insert("a", nullptr);
  test_bst.insert("b", nullptr);
  test_bst.insert("c", nullptr);
  test_bst.insert("d", nullptr);
  test_bst.insert("e", nullptr);
  test_bst.insert("f", nullptr);

  // Call the function, see what it says for this BST
  bool function_response = is_system_efficient(&test_bst);
  // If it says it's not efficient, then the test has passed.
  if (!function_response) {
    cout << "Test 1 for system_efficient PASSED." << endl;
  }
  // Otherwise, if the code thinks this tree is efficient, it has failed.
  else {
    cout << "Test 1 for system_efficient FAILED." << endl;
  }

  /* YOUR TESTS */

  // Test 2: the keys are inserted middle-first, so the 7 nodes form a perfectly
  // balanced tree of height 2. Since 2^2 = 4 <= 5 * 7 = 35, the expected answer
  // is true.
  BinarySearchTree balanced_bst;
  balanced_bst.insert("d", nullptr);
  balanced_bst.insert("b", nullptr);
  balanced_bst.insert("f", nullptr);
  balanced_bst.insert("a", nullptr);
  balanced_bst.insert("c", nullptr);
  balanced_bst.insert("e", nullptr);
  balanced_bst.insert("g", nullptr);

  if (is_system_efficient(&balanced_bst)) {
    cout << "Test 2 for system_efficient PASSED." << endl;
  } else {
    cout << "Test 2 for system_efficient FAILED." << endl;
  }

  // Test 3: 7 of the 8 keys form a descending line and only "i" branches off to
  // the right of the root, so the height is 6 and the deeper subtree is the left
  // one. Since 2^6 = 64 > 5 * 8 = 40, the expected answer is false.
  BinarySearchTree skewed_bst;
  skewed_bst.insert("h", nullptr);
  skewed_bst.insert("g", nullptr);
  skewed_bst.insert("f", nullptr);
  skewed_bst.insert("e", nullptr);
  skewed_bst.insert("d", nullptr);
  skewed_bst.insert("c", nullptr);
  skewed_bst.insert("b", nullptr);
  skewed_bst.insert("i", nullptr);

  if (!is_system_efficient(&skewed_bst)) {
    cout << "Test 3 for system_efficient PASSED." << endl;
  } else {
    cout << "Test 3 for system_efficient FAILED." << endl;
  }
}

int ontrack_tests() {
  string menu = "1. Add a post\n2. Get the next trending list\n3. Check user's trending post\n4. "
                "Check if a tree is efficient\n5. Show this menu\n6. Exit";

  cout << menu << endl;
  int command = 0;
  cout << "Enter command (1-6):" << endl;
  cin >> command;

  while (command != 6) {
    if (command == 1) {
      cout << "Enter the username of the poster:" << endl;
      string username;
      cin >> username;

      cout << "Enter the number of likes:" << endl;
      int likes;
      cin >> likes;

      Post *post = new Post;
      post->username = username;
      post->posted_at = time(0);
      post->likes = likes;
      post->comments = 0;

      add_post(post);

    } else if (command == 2) {
      cout << "Enter how many posts to read from the trending list:" << endl;
      int k;
      cin >> k;

      print_trending(k);
    } else if (command == 3) {
      cout << "Enter the username:" << endl;
      string username;
      cin >> username;

      Post *post = best_trending_of_user(username);
      if (post == nullptr) {
        cout << "User does not have any trending posts" << endl;
      } else {
        cout << "User's best trending post has " << post->likes << " likes." << endl;
      }
    } else if (command == 4) {
      int n;
      cout << "Enter number of nodes" << endl;
      cin >> n;
      BinarySearchTree temp = BinarySearchTree();
      cout << "Enter node keys:" << endl;
      for (int i = 0; i < n; i++) {
        string key;
        cin >> key;
        temp.insert(key, nullptr);
      }
      if (is_system_efficient(&temp)) {
        cout << "Tree is efficient" << endl;
      } else {
        cout << "Tree is not efficient" << endl;
      }
    } else if (command == 5) {
      cout << menu << endl;
    } else {
      cout << "Unknown command." << endl;
    }

    cout << "Enter command (1-6):" << endl;
    cin >> command;
    if (!cin) {
      cerr << "ERROR: could not read next command" << endl;
      return 1;
    }
  }

  return 0;
}

int main(int argc, char **) {
  if (argc == 2) {
    return ontrack_tests();
  }

  // Once the commands above are done, the tests for system efficiency will run here
  test_is_system_efficient();

  return 0;
}
