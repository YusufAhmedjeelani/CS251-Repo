#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>

using namespace std; // Adding the 'using namespace' directive

int main() {
    // Initialize containers
    vector<string> artists;
    unordered_map<string, int> streams;
    
    // Read the data from the file
    ifstream file("spotify_streams.txt");
    if (!file) {
        cerr << "Failed to open the file." << endl;
        return 1;
    }
    
    // Skip the header
    string header;
    getline(file, header);

    // Process the data and store it in containers
    string line;
    while (getline(file, line)) {
        size_t spacePos = line.find(' ');
        if (spacePos != string::npos) {
            string artist = line.substr(0, spacePos);
            int numStreams = stoi(line.substr(spacePos + 1));
            
            artists.push_back(artist);
            streams[artist] = numStreams;
        }
    }

    // Calculate the average number of streams
    int totalStreams = 0;
    for (const auto& entry : streams) {
        totalStreams += entry.second;
    }
    double averageStreams = static_cast<double>(totalStreams) / streams.size();
    cout << "Average number of streams: " << averageStreams << endl;

    // User input
    cout << "Enter an artist's name: ";
    string userInput;
    getline(cin, userInput);

    // Check if the artist exists in the data
    if (streams.find(userInput) != streams.end()) {
        int artistStreams = streams[userInput];
        cout << userInput << " has " << artistStreams << " streams." << endl;

        // Additional statistics
        if (artistStreams > averageStreams) {
            cout << "Above average streams." << endl;
        } else if (artistStreams < averageStreams) {
            cout << "Below average streams." << endl;
        } else {
            cout << "Average streams." << endl;
        }

        int songsInTopStreams = 0;
        for (const string& artist : artists) {
            if (artist == userInput) {
                songsInTopStreams++;
            }
        }

        if (songsInTopStreams > 1) {
            cout << "Multiple songs in the top streams." << endl;
        } else {
            cout << "No other songs in the top streams." << endl;
        }
    } else {
        cout << "Artist not found." << endl;
    }

    return 0;
}
