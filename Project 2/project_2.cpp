#include <bits/stdc++.h>
using namespace std;

// ================================== Book ============================= //

class Book {
private:
    string name;
    string author;
    vector<string> pages;

public:
    Book(string n, string a, vector<string> p) {
        name = n;
        author = a;
        pages = p;
    }

    string getName() const { return name; }
    string getAuthor() const { return author; }
    vector<string> getPages() const { return pages; }
    int getTotalPages() const { return pages.size(); }

    string getContent(int pageNumber) const {
        if (pageNumber < 0 || pageNumber >= (int)pages.size()) {
            return "Invalid Page Number";
        }
        return pages[pageNumber];
    }
};


// ================================== BookManager ============================= //

class BookManager {
private:
    vector<Book> books;

public:
    void addBook(const Book& book) {
        books.push_back(book);
    }

    vector<Book> getAllBooks() const { return books; }

    const Book* findBookByTitle(const string& title) const {
        for (const auto& book : books) {
            if (book.getName() == title) {
                return &book;
            }
        }
        return nullptr;
    }
};

// ================================== User ============================= //

class User {
private:
    string username;
    string password;
    string name;

public:
    User(string u, string p, string n) {
        username = u;
        password = p;
        name = n;
    }

    string getUserName() const { return username; }
    string getName() const { return name; }

    bool checkPassword(string inputPassword) const {
        return password == inputPassword;
    }
};


// ================================== Admin ============================= //

class Admin {
private:
    User user;

public:
    Admin(string u, string p, string n) : user(u, p, n) {
    }

    const User& getUser() const { return user; }

    void addBook(BookManager& manager, const Book& book) {
        manager.addBook(book);
    }
};


// ================================== ReadingSession ============================= //

class ReadingSession {
private:
    const Book* book;
    int currentPage;
    string lastReadDate;
    bool active;

public:

    ReadingSession(Book &b, string la) {
        book = &b;
        currentPage = 0;
        lastReadDate = la;
        active = true;
    }

    void nextPage() {
        if (currentPage < book->getTotalPages() - 1) {
            currentPage = currentPage + 1;
        } else {
            cout << "You are at the last page" << endl;
        }
    }

    void previousPage() {
        if (currentPage > 0) {
            currentPage = currentPage - 1;
        } else {
            cout << "You are at the first page" << endl;
        }
    }

    void stopReading() {
        active = false;
    }

    bool isActive() const { return active; }
    int getCurrentPage() const { return currentPage; }
    string getCurrentPageContent() const { return book->getContent(currentPage); }
    string getBookName() const { return book->getName(); }
    string getLastReadDate() const { return lastReadDate; }
};


// ================================== Customer ============================= //

class Customer {
private:
    User user;
    vector<ReadingSession> sessions;

public:
    Customer(string u, string p, string n) : user(u, p, n) {
    }

    const User& getUser() const { return user; }


    void startNewSession(Book& book, string date) {
        if (!sessions.empty() && sessions.back().isActive()) {
            sessions.back().stopReading();
        }
        ReadingSession newSession(book, date);
        sessions.push_back(newSession);
    }

    int getSessionsCount() const { return sessions.size(); }

    ReadingSession& getCurrentSession() { return sessions.back(); }

    vector<ReadingSession> getAllSessions() const { return sessions; }
};


// ================================== UserManager ============================= //

class UserManager {
private:
    vector<Admin> admins;
    vector<Customer> customers;

public:

    void signUpAdmin(string u, string p, string n) {
        Admin newAdmin(u, p, n);
        admins.push_back(newAdmin);
    }

    void signUpCustomer(string u, string p, string n) {
        Customer newCustomer(u, p, n);
        customers.push_back(newCustomer);
    }

    Admin* loginAdmin(string username, string password) {
        for (auto& a : admins) {
            if (a.getUser().getUserName() == username && a.getUser().checkPassword(password)) {
                return &a;
            }
        }
        return nullptr;
    }

    Customer* loginCustomer(string username, string password) {
        for (auto& c : customers) {
            if (c.getUser().getUserName() == username && c.getUser().checkPassword(password)) {
                return &c;
            }
        }
        return nullptr;
    }
};


// ============================ Print Helpers (View) ===================== //


void printSectionTitle(const string& title) {
    cout << "\n========== " << title << " ==========" << endl;
}

void printSubTitle(const string& title) {
    cout << "\n---- " << title << " ----" << endl;
}

void printBook(const Book& book) {
    cout << "  * " << book.getName() << " by " << book.getAuthor()
         << " (" << book.getTotalPages() << " pages)" << endl;
}

void printAllBooks(const BookManager& manager) {
    vector<Book> books = manager.getAllBooks();
    if (books.empty()) {
        cout << "  (No books in system yet)" << endl;
        return;
    }
    for (const auto& book : books) {
        printBook(book);
    }
}

void printSearchResult(const Book* result, const string& searchedTitle) {
    if (result != nullptr) {
        cout << "  Found \"" << searchedTitle << "\" -> "
             << result->getName() << " by " << result->getAuthor() << endl;
    } else {
        cout << "  \"" << searchedTitle << "\" was NOT found" << endl;
    }
}


void printUserProfile(const User& user) {
    cout << "  Username : " << user.getUserName() << endl;
    cout << "  Name     : " << user.getName() << endl;
}

void printSessionStatus(const ReadingSession& session) {
    cout << "  Book: " << session.getBookName()
         << " | Page: " << session.getCurrentPage()
         << " | Content: " << session.getCurrentPageContent()
         << " | Last read: " << session.getLastReadDate()
         << " | Active: " << (session.isActive() ? "Yes" : "No (Stopped)") << endl;
}

void printAllSessions(const vector<ReadingSession>& sessions) {
    if (sessions.empty()) {
        cout << "  (No reading history yet)" << endl;
        return;
    }
    for (const auto& s : sessions) {
        printSessionStatus(s);
    }
}

void printLoginResult(bool success, const string& role, const string& name) {
    if (success) {
        cout << "  [OK] " << role << " login success -> " << name << endl;
    } else {
        cout << "  [FAILED] " << role << " login failed" << endl;
    }
}


// ================================== main ============================= //

int main() {

    // ==================== 1) Book ===================== //
    printSectionTitle("Book Tests");

    Book b1("BOOK 1", "Ahmed", {"Page 0 content", "Page 1 content", "Page 2 content"});
    Book b2("BOOK 2", "Omar", {"Page 0 content 2", "Page 1 content 2", "Page 2 content 2"});

    cout << "  b1 page 2  -> " << b1.getContent(2) << endl;
    cout << "  b2 page -5 -> " << b2.getContent(-5) << endl;

    // ==================== 2) BookManager ===================== //
    printSectionTitle("BookManager Tests");

    BookManager manager;
    manager.addBook(b1);
    manager.addBook(b2);

    printSubTitle("All books in system");
    printAllBooks(manager);

    printSubTitle("Search results");
    printSearchResult(manager.findBookByTitle("BOOK 1"), "BOOK 1");
    printSearchResult(manager.findBookByTitle("book 2"), "book 2");

    // ==================== 3) User ===================== //
    printSectionTitle("User Tests");

    User u1("Mahmoud", "2212007", "Mahmoud");

    printSubTitle("View Profile");
    printUserProfile(u1);

    cout << "  Correct pass? : " << (u1.checkPassword("2212007") ? "true" : "false") << endl;
    cout << "  Wrong pass?   : " << (u1.checkPassword("2212025") ? "true" : "false") << endl;

    // ==================== 4) Admin ===================== //
    printSectionTitle("Admin Tests");

    Admin admin1("admin1", "pass123", "Mahmoud");

    printSubTitle("Admin Profile");
    printUserProfile(admin1.getUser());

    Book newBook("New Book", "Some Author", {"Page 0", "Page 1"});
    admin1.addBook(manager, newBook);

    printSubTitle("Books after admin added a new one");
    printAllBooks(manager);

    // ==================== 5) Customer + ReadingSession ===================== //
    printSectionTitle("Customer & ReadingSession Tests");

    Customer customer1("cust1", "pass456", "Mohamed");

    printSubTitle("Customer Profile");
    printUserProfile(customer1.getUser());

    // فتح أول سيشن
    customer1.startNewSession(b1, "2024-06-25");
    cout << "  Sessions count: " << customer1.getSessionsCount() << endl;

    ReadingSession& current = customer1.getCurrentSession();
    printSubTitle("Initial session status");
    printSessionStatus(current);

    current.nextPage();
    printSubTitle("After nextPage()");
    printSessionStatus(current);

    current.previousPage();
    printSubTitle("After previousPage()");
    printSessionStatus(current);

    // المستخدم يقفل السيشن الحالية
    current.stopReading();
    printSubTitle("After stopReading()");
    printSessionStatus(current);

    // بدء سيشن جديدة لكتاب تاني
    customer1.startNewSession(b2, "2024-06-26");
    printSubTitle("After navigating to another book (BOOK 2)");
    printSessionStatus(customer1.getCurrentSession());

    // عرض كل الـ history (كل الجلسات اللي عملها الCustomer)
    printSubTitle("Full reading history");
    printAllSessions(customer1.getAllSessions());

    // ==================== 6) UserManager ===================== //
    printSectionTitle("UserManager Tests");

    UserManager userManager;
    userManager.signUpAdmin("admin2", "adminPass", "Khaled");
    userManager.signUpCustomer("cust2", "custPass", "Laila");

    printSubTitle("Login attempts");

    Admin* loggedAdmin = userManager.loginAdmin("admin2", "adminPass");
    printLoginResult(loggedAdmin != nullptr, "Admin",
                      loggedAdmin != nullptr ? loggedAdmin->getUser().getName() : "");

    Admin* failedAdmin = userManager.loginAdmin("admin2", "wrongPass");
    printLoginResult(failedAdmin != nullptr, "Admin", "");

    Customer* loggedCustomer = userManager.loginCustomer("cust2", "custPass");
    printLoginResult(loggedCustomer != nullptr, "Customer",
                      loggedCustomer != nullptr ? loggedCustomer->getUser().getName() : "");

    Customer* failedCustomer = userManager.loginCustomer("notExist", "custPass");
    printLoginResult(failedCustomer != nullptr, "Customer", "");

    cout << "\n========== Done ==========" << endl;

    return 0;
}