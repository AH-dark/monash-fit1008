#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct ContactBook;
struct ContactBookNode;

// You may assume that the User->nickname always matches the nickname it is inserted under.
struct User {
  string nickname;
  string display_name;
  int user_score;
};

struct ContactBookNode {
  string nickname;
  User *associated_user;
  // This will remain a nullptr if we don't see a collision.
  ContactBook *recursed_book = nullptr;

  // Define this after the ContactBook struct is defined.
  ~ContactBookNode();
};

struct ContactBook {
  const int TABLE_SIZE = 26 + 1;

  // Depth determines how the hash table functions
  int depth = 0;
  int size = 0;
  ContactBookNode **table = new ContactBookNode *[TABLE_SIZE];

  ContactBook() : ContactBook(0) {}
  ContactBook(int start_depth) : depth(start_depth) {
    // new[] leaves the slots holding whatever was in memory already, so they have
    // to be emptied before any lookup or the destructor reads them.
    for (int i = 0; i < TABLE_SIZE; i++) {
      table[i] = nullptr;
    }
  }
  ~ContactBook() {
    for (int i = 0; i < TABLE_SIZE; i++) {
      delete table[i];
    }
    delete[] table;
  }

  int hash(const string &nickname) {
    // Use the depth parameter!
    if (depth < (int)nickname.length()) {
      return nickname[depth] - 'a';
    }
    // This nickname has run out of characters, so it takes the final slot.
    return TABLE_SIZE - 1;
  }

  void insert_user(const string &nickname, User *user_data) {
    // Task 1
    int position = hash(nickname);

    if (table[position] == nullptr) {
      // Nothing hashes here yet, so the contact can be stored directly.
      ContactBookNode *node = new ContactBookNode;
      node->nickname = nickname;
      node->associated_user = user_data;
      table[position] = node;
      size++;
      return;
    }

    if (table[position]->recursed_book == nullptr) {
      // A contact is already sitting here. The slot has to become a book of its
      // own, hashing one character further along, and the old contact moves into
      // it so that both names can be told apart.
      string old_nickname = table[position]->nickname;
      User *old_user = table[position]->associated_user;

      table[position]->recursed_book = new ContactBook(depth + 1);
      table[position]->nickname = "";
      table[position]->associated_user = nullptr;
      table[position]->recursed_book->insert_user(old_nickname, old_user);
    }

    table[position]->recursed_book->insert_user(nickname, user_data);
    size++;
  }

  User *retrieve_user(const string &nickname) {
    // Task 1
    int position = hash(nickname);

    if (table[position] == nullptr) {
      return nullptr;
    }
    if (table[position]->recursed_book != nullptr) {
      return table[position]->recursed_book->retrieve_user(nickname);
    }
    // A stored contact only answers to its own nickname, not to every nickname
    // that happens to hash here.
    if (table[position]->nickname == nickname) {
      return table[position]->associated_user;
    }
    return nullptr;
  }

  void delete_user(const string &nickname) {
    // Task 3
    int position = hash(nickname);

    if (table[position] == nullptr) {
      return;
    }

    if (table[position]->recursed_book == nullptr) {
      if (table[position]->nickname != nickname) {
        return;
      }
      delete table[position];
      table[position] = nullptr;
      size--;
      return;
    }

    ContactBook *inner_book = table[position]->recursed_book;
    int size_before = inner_book->size;
    inner_book->delete_user(nickname);
    if (inner_book->size == size_before) {
      // Nothing was removed further down, so nothing up here changes either.
      return;
    }
    size--;

    if (inner_book->size == 1) {
      collapse_node(table[position]);
    }
  }

  bool search(const string &nickname) {
    // Task 4
    if (depth >= (int)nickname.length()) {
      // Getting this far means the whole query has already been matched, so every
      // contact stored below this point starts with it.
      return size > 0;
    }

    int position = hash(nickname);
    if (table[position] == nullptr) {
      return false;
    }
    if (table[position]->recursed_book != nullptr) {
      return table[position]->recursed_book->search(nickname);
    }
    return has_prefix(table[position]->nickname, nickname);
  }

  // A book below the root only exists to resolve a collision. Once a single
  // contact is left there is no collision to resolve, so that contact is pulled
  // back up into the slot and the book is thrown away.
  static void collapse_node(ContactBookNode *node) {
    ContactBook *inner_book = node->recursed_book;

    // Every book nested inside this one still holds at least two contacts, so the
    // one remaining contact has to be stored directly in this table.
    ContactBookNode *only_contact = nullptr;
    for (int i = 0; i < inner_book->TABLE_SIZE; i++) {
      if (inner_book->table[i] != nullptr) {
        only_contact = inner_book->table[i];
      }
    }

    node->nickname = only_contact->nickname;
    node->associated_user = only_contact->associated_user;
    node->recursed_book = nullptr;

    // The book owns only_contact, so deleting the book frees that node too. The
    // User behind it belongs to main() and is left alone.
    delete inner_book;
  }

  static bool has_prefix(const string &nickname, const string &prefix) {
    return nickname.size() >= prefix.size() && nickname.compare(0, prefix.size(), prefix) == 0;
  }
};

ContactBookNode::~ContactBookNode() {
  // This needs to be defined after the ContactBook definition.
  delete recursed_book;
}

// Nicknames are only allowed to contain the lowercase characters a-z, so anything
// else would send hash() outside the bounds of the table. main() checks this before
// it hands anything to the ContactBook.
bool valid_nickname(const string &nickname) {
  if (nickname.empty()) {
    return false;
  }
  for (int i = 0; i < (int)nickname.length(); i++) {
    if (nickname[i] < 'a' || nickname[i] > 'z') {
      return false;
    }
  }
  return true;
}

int main() {
  ContactBook book;

  // The ContactBook only ever borrows a User*: insert_user stores the pointer, and
  // delete_user frees its own node but never the User behind it. So main() owns every
  // User it allocates, and is responsible for deleting them again.
  vector<User *> users;

  string menu = "1. Add a contact\n2. Retrieve a contact\n3. Remove a contact\n4. Search by "
                "prefix\n5. Show the number of contacts\n6. See the menu again\n7. Quit";
  int command = 6;
  while (command != 7) {
    switch (command) {
    case 1: {
      cout << "Enter the nickname:" << endl;
      string nickname;
      cin >> nickname;

      if (!valid_nickname(nickname)) {
        cout << "Nicknames must use the lowercase letters a-z only" << endl;
      } else if (book.retrieve_user(nickname) != nullptr) {
        // Checked here so that insert_user is only ever called on a nickname that
        // we know is free, and never has to throw.
        cout << "The nickname '" << nickname << "' is already taken" << endl;
      } else {
        cout << "Enter the display name:" << endl;
        string display_name;
        cin >> display_name;

        cout << "Enter the user score:" << endl;
        int user_score;
        cin >> user_score;

        User *user = new User;
        user->nickname = nickname;
        user->display_name = display_name;
        user->user_score = user_score;

        book.insert_user(nickname, user);
        users.push_back(user); // main() keeps hold of it so it can free it later.
        cout << "Added " << display_name << " under the nickname '" << nickname << "'" << endl;
      }
      break;
    }
    case 2: {
      cout << "Enter the nickname to retrieve:" << endl;
      string nickname;
      cin >> nickname;

      if (!valid_nickname(nickname)) {
        cout << "Nicknames must use the lowercase letters a-z only" << endl;
      } else {
        User *user = book.retrieve_user(nickname);
        if (user == nullptr) {
          cout << "No contact is saved under '" << nickname << "'" << endl;
        } else {
          cout << "Nickname: " << user->nickname << " | Display name: " << user->display_name
               << " | Score: " << user->user_score << endl;
        }
      }
      break;
    }
    case 3: {
      cout << "Enter the nickname to remove:" << endl;
      string nickname;
      cin >> nickname;

      User *user = valid_nickname(nickname) ? book.retrieve_user(nickname) : nullptr;
      if (user == nullptr) {
        // Checked here so that delete_user is only ever called on a nickname that
        // we know is present, and never has to throw.
        cout << "No contact is saved under '" << nickname << "'" << endl;
      } else {
        book.delete_user(nickname);

        // The book has dropped its node, so now main() frees the User itself.
        for (int i = 0; i < (int)users.size(); i++) {
          if (users[i] == user) {
            users.erase(users.begin() + i);
            break;
          }
        }
        delete user;
        cout << "Removed the contact '" << nickname << "'" << endl;
      }
      break;
    }
    case 4: {
      cout << "Enter the prefix to search for:" << endl;
      string prefix;
      cin >> prefix;

      if (!valid_nickname(prefix)) {
        cout << "Prefixes must use the lowercase letters a-z only" << endl;
      } else if (book.search(prefix)) {
        cout << "Yes - at least one contact has the prefix '" << prefix << "'" << endl;
      } else {
        cout << "No contact has the prefix '" << prefix << "'" << endl;
      }
      break;
    }
    case 5:
      cout << "The contact book holds " << book.size << " contact(s)" << endl;
      break;
    case 6:
      cout << menu << endl;
      break;
    default:
      break;
    }

    cout << "Enter command (1-7):" << endl;
    if (!(cin >> command)) {
      // End of input, or something that isn't a number - stop rather than loop forever.
      break;
    }
  }

  // Everything main() allocated, main() cleans up.
  for (int i = 0; i < (int)users.size(); i++) {
    delete users[i];
  }
  users.clear();

  return 0;
}
