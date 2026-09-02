#include <iostream>
#include <string>

#include "algorithms.h"
#include "data_structures.h"

using namespace std;

struct Post {
  int likes;
  string post_name;

  bool operator<(const Post &other) const {
    return likes < other.likes;
  }

  bool operator<=(const Post &other) const {
    return likes <= other.likes;
  }
};

struct PostAnalyser {
  int batch_size;
  LinkedList<BalancedSearchTree<Post> *> batches;

  PostAnalyser(int n) {
    batch_size = n;
  }

  ~PostAnalyser() {
    ListNode<BalancedSearchTree<Post> *> *current = batches.first_node;
    while (current != nullptr) {
      delete current->item;
      current = current->next;
    }
  }

  void add_batch(Post *post_batch) {
    Post *sorted_batch = new Post[batch_size];
    for (int i = 0; i < batch_size; i++) {
      sorted_batch[i] = post_batch[i];
    }

    merge_sort(sorted_batch, batch_size);
    BalancedSearchTree<Post> *batch_tree = new BalancedSearchTree<Post>(sorted_batch, batch_size);
    batches.append(batch_tree);
    delete[] sorted_batch;
  }

  void remove_post(Post post) {
    ListNode<BalancedSearchTree<Post> *> *current = batches.first_node;
    while (current != nullptr) {
      if (current->item->remove(post)) {
        return;
      }
      current = current->next;
    }
  }

  Post *least_popular_over_threshold(int threshold) {
    Post threshold_post;
    threshold_post.likes = threshold;
    threshold_post.post_name = "";

    Post *best_post = nullptr;
    ListNode<BalancedSearchTree<Post> *> *current = batches.first_node;
    while (current != nullptr) {
      Post *batch_result = current->item->least_greater_than(threshold_post);
      if (batch_result != nullptr &&
          (best_post == nullptr || batch_result->likes < best_post->likes)) {
        best_post = batch_result;
      }
      current = current->next;
    }

    return best_post;
  }
};

int main() {
  int n;
  cout << "Enter the batch size:" << endl;
  cin >> n;
  PostAnalyser analyser(n);

  string menu = "1. Add a batch\n2. Remove a post\n3. Find least popular post over a "
                "threshold\n4. See the menu again\n5. Quit";
  int command = 4;
  while (command != 5) {
    switch (command) {
    case 1: {
      Post *batch_post = new Post[n];
      for (int i = 0; i < n; i++) {
        cout << "Enter likes for post " << i << ":" << endl;
        int likes;
        cin >> likes;

        cout << "Enter post name for post " << i << ":" << endl;
        string post_name;
        cin >> post_name;

        batch_post[i].likes = likes;
        batch_post[i].post_name = post_name;
      }
      analyser.add_batch(batch_post);
      delete[] batch_post;
      break;
    }
    case 2: {
      cout << "Enter likes of the post to remove:" << endl;
      int likes;
      cin >> likes;

      Post post;
      post.likes = likes;
      post.post_name = "To be deleted";
      analyser.remove_post(post);
      break;
    }
    case 3: {
      cout << "Enter threshold:" << endl;
      int threshold;
      cin >> threshold;
      Post *result = analyser.least_popular_over_threshold(threshold);
      if (result == nullptr) {
        cout << "No such post exists" << endl;
      } else {
        cout << "Post found with " << result->likes << " likes" << endl;
      }
      break;
    }
    case 4:
      cout << menu << endl;
      break;
    default:
      break;
    }

    cout << "Enter command (1-5):" << endl;
    cin >> command;
    if (!cin) {
      cout << "ERROR: could not read next command" << endl;
      return 1;
    }
  }
  return 0;
}
