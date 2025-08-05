#include <iostream>
#include <opencv2/opencv.hpp>

using namespace cv;
using namespace std;

// Encrypt: Add key to each pixel value
void encryptImage(const string &inputPath, const string &outputPath, int key) {
    Mat image = imread(inputPath);

    if (image.empty()) {
        cerr << "Error: Could not open or find the image." << endl;
        return;
    }

    for (int y = 0; y < image.rows; y++) {
        for (int x = 0; x < image.cols; x++) {
            Vec3b &pixel = image.at<Vec3b>(y, x);

            pixel[0] = (pixel[0] + key) % 256; // Blue
            pixel[1] = (pixel[1] + key) % 256; // Green
            pixel[2] = (pixel[2] + key) % 256; // Red
        }
    }

    imwrite(outputPath, image);
    cout << "Image encrypted and saved to: " << outputPath << endl;
}

// Decrypt: Subtract key from each pixel value
void decryptImage(const string &inputPath, const string &outputPath, int key) {
    Mat image = imread(inputPath);

    if (image.empty()) {
        cerr << "Error: Could not open or find the image." << endl;
        return;
    }

    for (int y = 0; y < image.rows; y++) {
        for (int x = 0; x < image.cols; x++) {
            Vec3b &pixel = image.at<Vec3b>(y, x);

            pixel[0] = (pixel[0] - key + 256) % 256; // Blue
            pixel[1] = (pixel[1] - key + 256) % 256; // Green
            pixel[2] = (pixel[2] - key + 256) % 256; // Red
        }
    }

    imwrite(outputPath, image);
    cout << "Image decrypted and saved to: " << outputPath << endl;
}

int main() {
    char choice;
    string inputPath, outputPath;
    int key;

    cout << "Enter 'e' to encrypt or 'd' to decrypt: ";
    cin >> choice;
    cout << "Enter input image path: ";
    cin >> inputPath;
    cout << "Enter output image path: ";
    cin >> outputPath;
    cout << "Enter encryption key (number): ";
    cin >> key;

    if (choice == 'e')
        encryptImage(inputPath, outputPath, key);
    else if (choice == 'd')
        decryptImage(inputPath, outputPath, key);
    else
        cout << "Invalid choice!" << endl;

    return 0;
}
