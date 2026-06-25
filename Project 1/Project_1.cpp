#include <bits/stdc++.h>
using namespace std;

// =========== Helpers ============== //
int ToInt(string str) {
    istringstream iss(str);
    int num;
    iss >> num;
    return num;
}

vector<string> SplitString(string s, string delimiter = ",") {
    vector<string> strs;
    int pos = 0;
    string substr;
    while ((pos = (int) s.find(delimiter)) != -1) {
        substr = s.substr(0, pos);
        strs.push_back(substr);
        s.erase(0, pos + delimiter.length());
    }
    strs.push_back(s);
    return strs;
}

// ============================ Question ========================= //
class Question {
private:
    int question_id;
    int parent_question_id;
    int from_user_id;
    int to_user_id;
    bool is_anonymous_questions;
    string question_text;
    string answer_text;

public:
    Question() : question_id(-1), parent_question_id(-1), from_user_id(-1),
                 to_user_id(-1), is_anonymous_questions(true) {}

    Question(string line) {
        vector<string> substrs = SplitString(line);
        if (substrs.size() != 7) {
            cerr << "Invalid input line for Question\n";
            question_id = parent_question_id = from_user_id = to_user_id = -1;
            is_anonymous_questions = true;
            return;
        }
        question_id = ToInt(substrs[0]);
        parent_question_id = ToInt(substrs[1]);
        from_user_id = ToInt(substrs[2]);
        to_user_id = ToInt(substrs[3]);
        is_anonymous_questions = (ToInt(substrs[4]) != 0);
        question_text = substrs[5];
        answer_text = substrs[6];
    }

    int getQuestionId() const { return question_id; }
    int getFromUserId() const { return from_user_id; }
    int getToUserId() const { return to_user_id; }
    string GetQuestionText() const { return question_text; }
    string GetAnswerText() const { return answer_text; }
    void SetAnswer(const string &answer) { answer_text = answer; }
    bool IsAnswered() const { return !answer_text.empty(); }

    string ToString() const {
        ostringstream oss;
        oss << question_id << "," << parent_question_id << "," << from_user_id
            << "," << to_user_id << "," << is_anonymous_questions << ","
            << question_text << "," << answer_text;
        return oss.str();
    }

    void Print() const {
        cout << "Q(" << question_id << ") from User " << from_user_id
             << " to User " << to_user_id
             << (is_anonymous_questions ? " [Anonymous]" : "") << "\n";
        cout << "Question: " << question_text << "\n";
        if (IsAnswered())
            cout << "Answer: " << answer_text << "\n";
        else
            cout << "No answer yet.\n";
        cout << "-----------------------------\n";
    }
};

// ============================ User ========================= //
class User {
private:
    string username, password, name, email;
    bool allow_anonymous_questions;

public:
    User() : allow_anonymous_questions(true) {}
    User(string u, string p, string n, string em, bool b)
        : username(u), password(p), name(n), email(em),
          allow_anonymous_questions(b) {}

    string GetUsername() const { return username; }
    string GetPassword() const { return password; }
    string GetName() const { return name; }
    string GetEmail() const { return email; }
    bool GetAllowAnonymous() const { return allow_anonymous_questions; }

    string ToString() const {
        ostringstream oss;
        oss << username << ":" << password << ":" << name << ":" << email << ":" << allow_anonymous_questions;
        return oss.str();
    }

    void Print() const {
        cout << "User : " << username << "\n";
        cout << "Name : " << name << "\n";
        cout << "Email : " << email << "\n";
        cout << "Allow Anonymous? " << (allow_anonymous_questions ? "Yes" : "No") << "\n";
    }
};

// ============================ UsersManager ========================= //
class UsersManager {
private:
    vector<User> users;
    User current_user;

public:
    void LoadDatabase(const string &filename) {
        users.clear();
        ifstream in(filename);
        string line;
        while (getline(in, line)) {
            vector<string> substrs;
            int pos = 0;
            string temp = line;
            while ((pos = (int) temp.find(":")) != -1) {
                substrs.push_back(temp.substr(0, pos));
                temp.erase(0, pos + 1);
            }
            substrs.push_back(temp);
            if (substrs.size() == 5) {
                User u(substrs[0], substrs[1], substrs[2], substrs[3], ToInt(substrs[4]));
                users.push_back(u);
            }
        }
    }

    bool Login(const string &username, const string &password) {
        for (auto &u : users) {
            if (u.GetUsername() == username && u.GetPassword() == password) {
                current_user = u;
                return true;
            }
        }
        return false;
    }

    User GetCurrentUser() const { return current_user; }

    void ListUser() {
        for (auto &u : users) u.Print();
    }
};

// ============================ QuestionsManager ========================= //
class QuestionsManager {
private:
    vector<Question> questions;
    int next_question_id = 1;

public:
    void LoadDatabase(const string &filename) {
        questions.clear();
        ifstream in(filename);
        string line;
        while (getline(in, line)) {
            Question q(line);
            questions.push_back(q);
            next_question_id = max(next_question_id, q.getQuestionId() + 1);
        }
    }

    void SaveQuestion(const Question &q, const string &filename) {
        questions.push_back(q);
        ofstream out(filename, ios::app);
        out << q.ToString() << "\n";
        next_question_id++;
    }


    const vector<Question>& GetAll() const {
        return questions;
    }

    void ListQuestions() {
        for (auto &q : questions) q.Print();
    }

    void AnswerQuestion(int id, const string &answer, const string &filename) {
        for (auto &q : questions) {
            if (q.getQuestionId() == id) {
                q.SetAnswer(answer);
                break;
            }
        }
        ofstream out(filename);
        for (auto &q : questions) out << q.ToString() << "\n";
    }

    int GetNextId() const { return next_question_id; }
};

// =================== Ask Me System =================== //
class AskMeSystem {
private:
    UsersManager users_manager;
    QuestionsManager questions_manager;

public:
    void Load() {
        users_manager.LoadDatabase("users.txt");
        questions_manager.LoadDatabase("questions.txt");
    }

    void Run() {
        int choice;
        while (true) {
            cout << "\n===== AskMe Menu =====\n";
            cout << "1. Login\n";
            cout << "2. List Users\n";
            cout << "3. List Questions\n";
            cout << "4. Add Question\n";
            cout << "5. Answer Question\n";
            cout << "6. Exit\n";
            cout << "Enter choice: ";
            cin >> choice;

            if (choice == 1) {
                string username, password;
                cout << "Username: ";
                cin >> username;
                cout << "Password: ";
                cin >> password;
                if (users_manager.Login(username, password))
                    cout << "Login successful!\n";
                else
                    cout << "Login failed!\n";
            }
            else if (choice == 2) {
                users_manager.ListUser();
            }
            else if (choice == 3) {
                User u = users_manager.GetCurrentUser();
                int my_id = 1;
                cout << "\n=== My Questions ===\n";
                for (auto &q : questions_manager.GetAll()) {
                    if (q.getToUserId() == my_id) {
                        q.Print();
                    }
                }
            }

            else if (choice == 4) {
                User u = users_manager.GetCurrentUser();
                int from_id = 1;
                cout << "Enter to_user_id: ";
                int to_id;
                cin >> to_id;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                string text;
                cout << "Enter question text: ";
                getline(cin, text);

                int id = questions_manager.GetNextId();
                Question q(
                    to_string(id) + ",-1," +
                    to_string(from_id) + "," +
                    to_string(to_id) + ",0," +
                    text + ","
                );
                questions_manager.SaveQuestion(q, "questions.txt");
                cout << "Question added!\n";
            }

            else if (choice == 5) {
                int id;
                cout << "Enter question ID to answer: ";
                cin >> id;
                cin.ignore();
                string answer;
                cout << "Enter your answer: ";
                getline(cin, answer);
                questions_manager.AnswerQuestion(id, answer, "questions.txt");
                cout << "Answer saved!\n";
            }
            else if (choice == 6) {
                cout << "Goodbye!\n";
                break;
            }
        }
    }
};

// =================== main =================== //
int main() {
    AskMeSystem system;
    system.Load();
    system.Run();
    return 0;
}
