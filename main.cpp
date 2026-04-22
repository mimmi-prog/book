#include <iostream>
#include <fstream>

using namespace std;

void splitline(string& title, string& author, int& rating, string const& line) {
    size_t first = line.find(",");
    size_t second = line.find(",", first+1);

    title = line.substr(0, first);
    author = line.substr(first + 2, second - first - 2);
    rating = stoi(line.substr(second + 2));

    return;
}

int main(int argc, char* argv[]) {
    if (argc < 2) { return 1; }
    std::string command = argv[1];

    if (command == "add") {
        // book add <title> <author> <rating>

        if (argc < 5) { cerr << "Usage: book add <title> <author> <rating>\n"; return 1; }
        std::string title = argv[2];
        std::string author = argv[3];
        int rating = stoi(argv[4]);

        ofstream catalog("./catalog.csv", ios::app);
        catalog << title << ", "
                << author << ", "
                << rating << "\n";
    } else if (command == "list") {
        // book list

        ifstream catalog("./catalog.csv");
        string line;
        while (getline(catalog, line)) {
            cout << line << "\n";
        }
    } else if (command == "search") {
        // book search --title <title>
        // book search --author <author>
        // book search --rating <rating>

        if (argc < 4) { cerr << "Usage: book search --title/author/rating <title/author/rating>\n"; return 1; }
        string flag = argv[2];
        string query = argv[3];

        ifstream catalog("./catalog.csv");
        string line;

        while (getline(catalog, line)) {
            string title;
            string author;
            int rating;

            splitline(title, author, rating, line);

            if (flag == "--author" && author == query) { cout << line << endl; }
            if (flag == "--title" && title == query) { cout << line << endl; }
            if (flag == "--rating" && rating == stoi(query)) { cout << line << endl; }
        }
    } else if (command == "help") {
        cout << "book add <title> <author> <rating>\n"
             << "book search --title/author/rating <title/author/rating>\n"
             << "book list\n";
    }
    return 0;
}


