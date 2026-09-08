#include <iostream>
#include <string>

#include "hash_table.h"

using namespace std;

// Record of the followers of one user
struct FollowersRecord {
  // The number of followers this record represents
  int n = 0;
  // The string array of those followers' usernames
  string *followers = nullptr;

  string serialise() {
    string record = "";
    for (int i = 0; i < n; i++) {
      if (i > 0) {
        record += "-";
      }
      record += followers[i];
    }
    return record;
  }

  void deserialise(string record) {
    delete[] followers;
    followers = nullptr;
    n = 0;

    if (record == "") {
      return;
    }

    int record_length = record.length();
    n = 1;
    for (int i = 0; i < record_length; i++) {
      if (record[i] == '-') {
        n++;
      }
    }

    followers = new string[n];
    int follower_index = 0;
    int follower_start = 0;
    for (int i = 0; i <= record_length; i++) {
      if (i == record_length || record[i] == '-') {
        followers[follower_index] = record.substr(follower_start, i - follower_start);
        follower_index++;
        follower_start = i + 1;
      }
    }
  }

  ~FollowersRecord() {
    delete[] followers;
  }
};

struct FollowersDatabase {
  HashTable ht;

  void add_follower(string username, string follower) {
    FollowersRecord record;
    try {
      record.deserialise(ht.search(username));
    } catch (const string) {
    }

    for (int i = 0; i < record.n; i++) {
      if (record.followers[i] == follower) {
        return;
      }
    }

    string *new_followers = new string[record.n + 1];
    for (int i = 0; i < record.n; i++) {
      new_followers[i] = record.followers[i];
    }
    new_followers[record.n] = follower;

    delete[] record.followers;
    record.followers = new_followers;
    record.n++;
    ht.insert(username, record.serialise());
  }

  void delete_follower(string username, string follower) {
    FollowersRecord record;
    try {
      record.deserialise(ht.search(username));
    } catch (const string) {
      return;
    }

    int follower_position = -1;
    for (int i = 0; i < record.n; i++) {
      if (record.followers[i] == follower) {
        follower_position = i;
      }
    }

    if (follower_position == -1) {
      return;
    }

    string *new_followers = nullptr;
    if (record.n > 1) {
      new_followers = new string[record.n - 1];
    }

    int new_position = 0;
    for (int i = 0; i < record.n; i++) {
      if (i != follower_position) {
        new_followers[new_position] = record.followers[i];
        new_position++;
      }
    }

    delete[] record.followers;
    record.followers = new_followers;
    record.n--;
    ht.insert(username, record.serialise());
  }

  void print_followers(string username) {
    FollowersRecord record;
    try {
      record.deserialise(ht.search(username));
    } catch (const string) {
      cout << "User does not have any followers" << endl;
      return;
    }

    if (record.n == 0) {
      cout << "User does not have any followers" << endl;
      return;
    }

    for (int i = 0; i < record.n; i++) {
      cout << record.followers[i] << endl;
    }
  }
};

int ontrack_tests() {
  FollowersDatabase db;

  string menu = "1. Add new follower for a user\n2. Remove a follower from a user\n3. Print all "
                "followers of a user\n4. See the menu\n5. Quit";

  cout << menu << endl;
  int command = 0;
  cout << "Enter command (1-5):" << endl;
  cin >> command;

  while (command != 5) {
    // The hash table methods throw when they are empty / non existant, so we wrap
    // each action in a try/catch and report the error instead of crashing.
    try {
      if (command == 1) {
        cout << "Enter the username of the user who was followed:" << endl;
        string username;
        cin >> username;

        cout << "Enter the username of the follower:" << endl;
        string follower;
        cin >> follower;

        db.add_follower(username, follower);
      } else if (command == 2) {
        cout << "Enter the username of the user who was unfollowed:" << endl;
        string username;
        cin >> username;

        cout << "Enter the username of the unfollower:" << endl;
        string unfollower;
        cin >> unfollower;

        db.delete_follower(username, unfollower);
      } else if (command == 3) {
        cout << "Enter a username to see their followers:" << endl;
        string username;
        cin >> username;

        db.print_followers(username);
      } else if (command == 4) {
        cout << menu << endl;
      } else {
        cout << "Unknown command." << endl;
      }
    } catch (const string error) {
      cout << "Error: " << error << endl;
    }

    cout << "Enter command (1-5):" << endl;
    cin >> command;
    if (!cin) {
      cerr << "ERROR: Could not read next command" << endl;
      return 1;
    }
  }
  return 0;
}

int main(int argc, char **) {
  if (argc == 2) {
    return ontrack_tests();
  }
  return 0;
}
