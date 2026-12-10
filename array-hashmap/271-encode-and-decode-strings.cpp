#include <string>
#include <vector>
using namespace std;

// Solution: length-prefix encoding
// - encode each string as "<length>#<string>"
// - decode by reading the length first, then extracting exactly that many characters
// - works even if strings contain '#' or are empty
// Time Complexity: O(n) - n is total number of characters
// Space Complexity: O(n)
class Codec {
    public:

        // Encodes a list of strings to a single string.
        string encode(vector<string>& strs) {
            string encoded = "";
            for (const string& s : strs) {
                encoded += to_string(s.length()) + "#" + s;
            }
            return encoded;
        }

        // Decodes a single string to a list of strings.
        vector<string> decode(string s) {
            vector<string> decoded;
            size_t i = 0;

            while (i < s.length()) {
                size_t delimPos = s.find('#', i);
                size_t length = stoi(s.substr(i, delimPos - i));

                decoded.push_back(s.substr(delimPos + 1, length));
                i = delimPos + length + 1;
            }
            return decoded;
        }
};

// Your Codec object will be instantiated and called as such:
// Codec codec;
// codec.decode(codec.encode(strs));