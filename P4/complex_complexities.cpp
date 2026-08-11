#include <ctime>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

/// This implementation of bubble sort is slightly different (and faster)
void bubble_sort(string items[], int n) {
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n - i - 1; j++) {
      if (items[j] > items[j + 1]) {
        string temp = items[j];
        items[j] = items[j + 1];
        items[j + 1] = temp;
      }
    }
  }
}

bool binary_search(string items[], int n, string target) {
  int low = 0;
  int high = n - 1;

  while (low <= high) {
    int mid = (low + high) / 2;
    if (items[mid] == target) {
      return true;
    } else if (items[mid] < target) {
      low = mid + 1;
    } else {
      high = mid - 1;
    }
  }

  return false;
}

bool linear_search(string items[], int n, string target) {
  for (int i = 0; i < n; i++) {
    if (items[i] == target) {
      return true;
    }
  }

  return false;
}

int user_score(bool liked, bool commented, bool shared) {
  int score = 0;

  if (liked) {
    score += 1;
  }
  if (commented) {
    score += 3;
  }
  if (shared) {
    score += 5;
  }

  if (liked && commented && shared) {
    score += 12;
  } else if (commented && shared) {
    score += 8;
  } else if (liked && shared) {
    score += 6;
  } else if (liked && commented) {
    score += 4;
  }

  return score;
}

int count_liked(string sorted_likes[], int l, string comments[], int c, string shares[], int s) {
  // Assumes the input likes array are sorted by the username.
  int score = 0;

  // Score every user who liked the post.
  for (int i = 0; i < l; i++) {
    string user = sorted_likes[i];

    bool liked = true;
    bool commented = linear_search(comments, c, user);
    bool shared = linear_search(shares, s, user);

    score += user_score(liked, commented, shared);
  }
  return score;
}

int count_comment_no_like(string sorted_likes[], int l, string comments[], int c, string shares[],
                          int s) {
  // Assumes the input likes array are sorted by the username.
  int score = 0;

  // Score every user who commented but did not like the post.
  for (int i = 0; i < c; i++) {
    string user = comments[i];

    bool liked = binary_search(sorted_likes, l, user);

    if (!liked) {
      bool commented = true;
      bool shared = linear_search(shares, s, user);

      score += user_score(liked, commented, shared);
    }
  }
  return score;
}

int count_only_share(string sorted_likes[], int l, string comments[], int c, string shares[],
                     int s) {
  // Assumes the input likes array are sorted by the username.
  int score = 0;

  // Score every user who shared but did not like or comment on the post.
  for (int i = 0; i < s; i++) {
    string user = shares[i];

    bool liked = binary_search(sorted_likes, l, user);
    bool commented = linear_search(comments, c, user);

    if (!liked && !commented) {
      bool shared = true;

      score += user_score(liked, commented, shared);
    }
  }
  return score;
}

int engagement_score(string likes[], int l, string comments[], int c, string shares[], int s) {
  bubble_sort(likes, l);

  int score = 0;
  score += count_liked(likes, l, comments, c, shares, s);
  score += count_comment_no_like(likes, l, comments, c, shares, s);
  score += count_only_share(likes, l, comments, c, shares, s);

  return score;
}

// -----------------------------------------------------
// Everything below this line is the measuring harness.
// -----------------------------------------------------

/// Builds a username such as "like0000042". The number is padded to a fixed
/// width so that alphabetical order and numeric order are the same, which lets
/// me hand bubble_sort a properly reversed array.
string make_name(string prefix, int number) {
  string digits = to_string(number);
  while (digits.size() < 7) {
    digits = "0" + digits;
  }
  return prefix + digits;
}

/// Fills the three arrays for one timing run.
/// The prefixes differ, so no username appears in two arrays. That is the worst
/// case: every linear search runs to the end and every binary search uses all
/// of its halving steps before failing. The likes are written backwards so
/// bubble_sort also faces its worst case.
void build_input(string likes[], int l, string comments[], int c, string shares[], int s) {
  for (int i = 0; i < l; i++) {
    likes[i] = make_name("like", l - 1 - i);
  }
  for (int i = 0; i < c; i++) {
    comments[i] = make_name("comment", i);
  }
  for (int i = 0; i < s; i++) {
    shares[i] = make_name("share", i);
  }
}

/// The worst case number of username comparisons predicted by my analysis:
///   l(l-1)/2 + l*c + l*s + 2*c*s + 2*(c+s)*(floor(log2(l)) + 1)
long long predicted_operations(int l, int c, int s) {
  // One halving step per binary search probe.
  long long probes = 0;
  int span = l;
  while (span > 0) {
    probes += 1;
    span = span / 2;
  }

  long long ll = l;
  long long cc = c;
  long long ss = s;

  return ll * (ll - 1) / 2 + ll * cc + ll * ss + 2 * cc * ss + 2 * (cc + ss) * probes;
}

/// Runs engagement_score once on inputs of the given size and reports the time.
void time_one_size(int n) {
  string *likes = new string[n];
  string *comments = new string[n];
  string *shares = new string[n];
  build_input(likes, n, comments, n, shares, n);

  clock_t start = clock();
  int score = engagement_score(likes, n, comments, n, shares, n);
  clock_t finish = clock();

  double milliseconds = 1000.0 * (finish - start) / CLOCKS_PER_SEC;
  long long operations = predicted_operations(n, n, n);

  // Time per predicted operation. If the analysis is right this stays flat.
  double nanoseconds_each = milliseconds * 1000000.0 / operations;

  cout << setw(7) << n << setw(16) << operations << setw(14) << fixed << setprecision(3)
       << milliseconds << setw(12) << setprecision(2) << nanoseconds_each << setw(10) << score
       << endl;

  delete[] likes;
  delete[] comments;
  delete[] shares;
}

int main() {
  // The example from the task sheet, to show the function still works.
  string likes[4] = {"Nora", "Ethan", "Maya", "Liam"};
  string comments[3] = {"Ethan", "Maya", "Zara"};
  string shares[3] = {"Nora", "Maya", "Oscar"};
  int l = 4;
  int c = 3;
  int s = 3;
  int score = engagement_score(likes, l, comments, c, shares, s);
  cout << "Engagement score for this post is " << score << endl;

  // Five input sizes, each one double the previous, with l = c = s = n.
  int sizes[5] = {1000, 2000, 4000, 8000, 16000};

  cout << endl;
  cout << setw(7) << "n" << setw(16) << "operations" << setw(14) << "time (ms)" << setw(12)
       << "ns per op" << setw(10) << "score" << endl;
  for (int i = 0; i < 5; i++) {
    time_one_size(sizes[i]);
  }

  return 0;
}
