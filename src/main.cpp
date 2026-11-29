#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

string resolveImageName(string name) {
    if (!name.empty() && name.front() == '"' && name.back() == '"') {
        name = name.substr(1, name.size() - 2);
    }

    ifstream test(name, ios::binary);
    if (test) return name;

    string imageName = "image\\" + name;
    test.close();
    test.open(imageName, ios::binary);
    if (test) return imageName;

    if (name.find('.') == string::npos) {
        string bmpName = name + ".bmp";
        test.close();
        test.open(bmpName, ios::binary);
        if (test) return bmpName;

        bmpName = "image\\" + name + ".bmp";
        test.close();
        test.open(bmpName, ios::binary);
        if (test) return bmpName;
    }
    return name;
}

// Reads a file and returns all its bytes
vector<char> readFile(string name) {
    ifstream f(name, ios::binary);
    vector<char> data((istreambuf_iterator<char>(f)), istreambuf_iterator<char>());
    return data;
}

bool isBmp(const vector<char>& img) {
    if (img.size() < 54 || img[0] != 'B' || img[1] != 'M') return false;

    int pixelOffset =
        (unsigned char)img[10] |
        ((unsigned char)img[11] << 8) |
        ((unsigned char)img[12] << 16) |
        ((unsigned char)img[13] << 24);

    return pixelOffset > 0 && pixelOffset < (int)img.size();
}

int bmpPixelOffset(const vector<char>& img) {
    return (unsigned char)img[10] |
           ((unsigned char)img[11] << 8) |
           ((unsigned char)img[12] << 16) |
           ((unsigned char)img[13] << 24);
}

void hideMessage() {
    string inName, outName, msg;

    cout << "Image name (example image\\image.bmp): ";
    getline(cin, inName);
    inName = resolveImageName(inName);
    vector<char> img = readFile(inName);
    if (!isBmp(img)) {
        cout << "Image not found or not a valid BMP file: " << inName << "\n";
        return;
    }

    cout << "Type your secret message: ";
    getline(cin, msg);
    msg = msg + '\0';          // '\0' = end of message

    int pos = bmpPixelOffset(img);
    if (msg.size() * 8 > img.size() - pos) {
        cout << "Message is too long!\n";
        return;
    }

    cout << "Name for new image (example secret.bmp): ";
    getline(cin, outName);

    // Start after the BMP pixel data header.
    for (int k = 0; k < msg.size(); k++) {
        for (int i = 7; i >= 0; i--) {
            int bit = (msg[k] >> i) & 1;        // take 1 bit of the letter
            img[pos] = (img[pos] & 254) | bit;  // put it in the last bit of the image byte
            pos++;
        }
    }

    ofstream out(outName, ios::binary);
    if (!out) {
        cout << "Could not create output image: " << outName << "\n";
        return;
    }
    out.write(&img[0], img.size());
    cout << "Done! Message hidden in " << outName << endl;
}

void readMessage() {
    string name, msg = "";

    cout << "Image name to read from: ";
    getline(cin, name);
    name = resolveImageName(name);
    vector<char> img = readFile(name);
    if (!isBmp(img)) {
        cout << "Image not found or not a valid BMP file: " << name << "\n";
        return;
    }

    int pos = bmpPixelOffset(img);
    while (pos + 8 <= img.size()) {
        int letter = 0;
        for (int i = 0; i < 8; i++) {
            letter = letter * 2 + (img[pos] & 1);   // read the last bit
            pos++;
        }
        if (letter == 0) break;                      // end of message
        msg = msg + (char)letter;
    }

    cout << "Secret message: " << msg << endl;
}

int main() {
    string choice;
    while (choice != "3") {
        cout << "\n1. Hide message\n2. Read message\n3. Exit\n";
        cout << "Choice: ";
        getline(cin, choice);

        if (choice == "1") hideMessage();
        else if (choice == "2") readMessage();
    }
    return 0;
}
// test change
