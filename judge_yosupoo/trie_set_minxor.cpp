#include<bits/stdc++.h>

using namespace std;


// dictionary that supports UNIQUE words
struct Trie {
    // char -> child corresponding to that character
    map< char , unique_ptr<Trie> > children;
    

    void add_word (string word) {
        
        Trie* crt_node = this;

        for (auto letter : word) {
            if (crt_node->children.find(letter) == crt_node->children.end()) {
                crt_node->children[letter] = make_unique<Trie>();
            }
            crt_node = crt_node->children[letter].get();
            
        }
    }

    // mi-e lene // nvm...
    // supports the case where word does not exist in Trie
    void remove_word (string word) {
        
        function<bool(Trie* , int)> rem = [&] (Trie* crt_node , int position) {
            if (position == word.size()) return true;
            
            bool return_value = 0;
            char letter = word[position];
            if (crt_node->children.find(letter) == crt_node->children.end()) {
                return false;
            }
            else {
                if (rem(crt_node->children[letter].get() , position+1)) {
                    return_value = 1;
                    if (crt_node->children[letter].get()->children.size() == 0)
                        crt_node->children.erase(letter);
                }
            }
            return return_value;
        };

        rem(this , 0);
    }
};

string to_binary_string (int x) {
    string ret = "";
    for (int bit = 1 << 29; bit > 0; bit >>= 1) {
        if (x & bit) ret.push_back('1');
        else ret.push_back('0');
    }
    return ret;
}

int min_xor (Trie* root , int x) {
    string word = to_binary_string(x);
    int result = 0;
    for (auto letter : word) {
        if (letter == '0') {
            if (root->children.find('0') != root->children.end()) {
                result = (result << 1);
                root = root->children['0'].get();
            }
            else {
                assert(root->children.find('1') != root->children.end());
                result = (result << 1) + 1;
                root = root->children['1'].get();
            }
        }
        else {
            if (root->children.find('1') != root->children.end()) {
                result = result << 1;
                root = root->children['1'].get();
            }
            else {
                assert(root->children.find('0') != root->children.end());
                result = (result << 1) + 1;
                root = root->children['0'].get();
            }
        }
    }
    return result;
}

int main () {

    // freopen("../../input.txt" , "r" , stdin);
    Trie* root = new Trie();
    int q; cin >> q;
    while (q--){
        // cerr << "?";
        int type , x; cin >> type >> x;
        if (type == 0) {
            root->add_word(to_binary_string(x));
        }
        else if (type == 1) {
            root->remove_word(to_binary_string(x));
        }
        else cout << min_xor(root , x) << '\n';
    }

    return 0;
}