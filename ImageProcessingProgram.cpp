#include <iostream>
#include "Image_Class.h"
#include <string>
#include <algorithm>
#include <filesystem>
#include <cctype>
#include <cmath>
#include <vector>
#include <map>
using namespace std;

Image save_image(Image& current_image, const string& filename) {
    string choice;

    cout << "\n1) Save in the current file. \n2) Save in a new file." 
         << "\nEnter your choice 1/2: ";
    cin >> choice;
 
    // saving in the currnt file
    if (choice == "1") {
        current_image.saveImage(filename);
        cout << "Image saved successfully" << endl << endl;
    
    } 

    // saving in a new file
    else if (choice == "2") {
        string new_filename, ext;
        cout << "\nPlease enter a name to store the new image: ";
        cin >> new_filename;
        cout << "Specify the extension jpg/jpeg/bmp/png: ";
        cin >> ext;

        // check the validity of the extension
        while (ext != "jpg" && ext != "jpeg" && ext != "png" && ext != "bmp"){
            cout << "Please enter a valid extension jpg/jpeg/bmp/png: ";
            cin >> ext;
        }
        
        new_filename = new_filename + "." + ext;
        current_image.saveImage(new_filename);
        cout << "Image saved successfully" << endl << endl;
        
    } 

    else {
        cout << "Error! Invalid choice" ;
        save_image(current_image, filename);
    }
    return current_image;
}


Image loadImage(Image& image , string& filename){
    string choice1;
    // ask the user if he wanna save the image or not
    cout<<"\nDo you want to save your image before loading a new one ?\n"
        <<"1) yes\n2) No\nEnter 1/2: ";
    cin>>choice1;

    if (choice1 == "1"){
        save_image(image , filename);
    }
    else if (choice1 == "2"){
    }
    
    else{
        cout<<"Error! Invalid choice\n";
            loadImage(image , filename);
    }

    cout << "\nPlease enter the name of your image: ";
    cin >> filename;
    while (!std::filesystem::exists(filename)) {
        cout << "File does not exist. Please enter a valid filename: ";
        cin >> filename;
    }
    Image current_image(filename);
    return current_image;
}


Image GrayScale_Image(Image& current_image){

    Image image = current_image;

    for (int i = 0; i < image.width; ++i) {
        for (int j = 0; j < image.height; ++j) {
            unsigned int avg = 0;

            // Calculate the average value of RGB channels
            for (int k = 0; k < image.channels; ++k) {
                avg += image(i, j, k);
            }
            avg /= 3; // Divide by the number of channels (3) to get the average

            // Set each channel to the calculated average value
            for (int k = 0; k < 3; ++k) {
                image(i, j, k) = avg;
            }
        }
    }

    current_image = image;
    return current_image;
}


Image Black_and_white(Image& current_image){

    const int threshold =128;
    Image image = current_image;
    
    // turn the image to grayscale first
    for(int i=0; i<image.width; ++i){
        for(int j=0; j<image.height; ++j){
            unsigned int average=0;
            for(int k=0; k<3; ++k){
                average+= image(i,j,k);
            }
            average/=3;

            image(i,j,0)=average;
            image(i,j,1)=average;
            image(i,j,2)=average;
            
            // convert to black and white based on the threshold value
            if(image(i,j,0)> threshold){
                image(i,j,0)=255;
                image(i,j,1)=255;
                image(i,j,2)=255;
            }
            else{
                image(i,j,0)=0;
                image(i,j,1)=0;
                image(i,j,2)=0;
            }
        }
    }
    current_image = image;
    return current_image;
}


Image Invert_image(Image& current_image) {

    Image image = current_image;
    for (int i = 0; i < image.width; ++i) {
        for (int j = 0; j < image.height; ++j) {
            // Get the RGB values of the current pixel
            int r = image(i, j, 0);
            int g = image(i, j, 1);
            int b = image(i, j, 2);

            // Invert the colors by subtracting each value from 255
            image(i, j, 0) = 255 - r; 
            image(i, j, 1) = 255 - g; 
            image(i, j, 2) = 255 - b; 
        }
    }

    current_image = image;
    return current_image;
}


Image MergeImages (Image& current_image){

    Image img = current_image;
    string choice, filename;
    bool valid_choice = false;

    while (!valid_choice) {
        cout << "\nChoose what version:\n 1)Crop to minimum dimensions\n 2)Resize to maximum dimensions\n" << "Enter 1/2: ";
        cin >> choice;

        if (choice == "1" || choice == "2") {
            valid_choice = true;
        } else {
            cout << "Error! Invalid choice\n";
        }
    }
    // Crop to minimum dimensions
    if(choice == "1"){
        string image_file2;
        cout << "Enter the filename of the second colored image: ";
        cin >> image_file2;
        while (!std::filesystem::exists(filename)) {
            cout << "File does not exist. Please enter a valid filename: ";
            cin >> filename;
        }

        Image image1(filename);
        Image image2(image_file2);

        // Calculate the dimensions for the merged image
        int merge_width = min(image1.width, image2.width);
        int merge_height = min(image1.height, image2.height);
        int merge_channels = max(image1.channels, image2.channels);

        Image merged_image(merge_width, merge_height);

        // Merge the images pixel by pixel by taking the average
        for (int i = 0; i < merge_width; ++i) {
            for (int j = 0; j < merge_height; ++j) {
                for (int k = 0; k < merge_channels; ++k) {
                        merged_image(i, j, k) = (image1(i, j, k) + image2(i, j, k)) / 2;
                    
                }
            }
        }

        current_image = merged_image;
    }

    // Resize to maximum dimensions
    else if (choice == "2")
    {
        string image_file2;
        cout << "Enter the filename of the second image: ";
        cin >> image_file2;
        while (!std::filesystem::exists(filename)) {
            cout << "File does not exist. Please enter a valid filename: ";
            cin >> filename;
        }

        Image image1(filename);
        Image image2(image_file2);

        int merge_width = max(image1.width, image2.width);
        int merge_height = max(image1.height, image2.height);
        int merge_channels = max(image1.channels, image2.channels);

        Image resized_image1(merge_width, merge_height);
        Image resized_image2(merge_width, merge_height);

        // Calculate scale factors for resizing
        float scale_w1 = static_cast<float>(image1.width) / merge_width;
        float scale_h1 = static_cast<float>(image1.height) / merge_height;
        float scale_w2 = static_cast<float>(image2.width) / merge_width;
        float scale_h2 = static_cast<float>(image2.height) / merge_height;

        // Resize the first image
        for (int i = 0; i < merge_width; ++i) {
            for (int j = 0; j < merge_height; ++j) {
                for (int k = 0; k < merge_channels; ++k) {
                    resized_image1(i, j, k) = image1(static_cast<int>(i * scale_w1), static_cast<int>(j * scale_h1), k);
                }
            }
        }

        // Resize the second image
        for (int i = 0; i < merge_width; ++i) {
            for (int j = 0; j < merge_height; ++j) {
                for (int k = 0; k < merge_channels; ++k) {
                    resized_image2(i, j, k) = image2(static_cast<int>(i * scale_w2), static_cast<int>(j * scale_h2), k);
                }
            }
        }

        Image merged_image(merge_width, merge_height);

        // Merge the resized images pixel by pixel by taking the average
        for (int i = 0; i < merge_width; ++i) {
            for (int j = 0; j < merge_height; ++j) {
                for (int k = 0; k < merge_channels; ++k) {
                    merged_image(i, j, k) = (resized_image1(i, j, k) + resized_image2(i, j, k)) / 2;
                }
            }
        }
        current_image = merged_image;
    }
    return current_image;
}


Image Flip(Image& current_image){

    Image img = current_image;
    string choice;
    cout << "\n1) Horizontal flip\n2) Vertical flip\n" << "Enter 1/2: ";
    cin >> choice;

    if(choice == "1"){
        // intialize an empty image with the same size of the current one
        Image flipped_img(img.width, img.height);

        for(int i=0; i<img.width; ++i){
            for(int j=0; j<img.height; ++j){
                for(int k=0; k<3; ++k){
                    flipped_img(i, j, k) = img(img.width-i-1, j, k);
                }
            }
        }

        current_image = flipped_img;
    }

    else if(choice == "2"){
        // intialize an empty image with the same size of the current one
        Image flipped_img(img.width, img.height);

        for(int i=0; i<img.width; ++i){
            for(int j=0; j<img.height; ++j){
                for(int k=0; k<3; ++k){
                    flipped_img(i, j, k) = img(i, img.height-j-1, k);
                }
            }
        }

        current_image = flipped_img; 
    }
    else{
        cout << "Error! Invalid choice\n";
        Flip(current_image);
    }

    return current_image;
}


// Function to rotate the image 90 degrees clockwise
Image rotate90DegreesClockwise(Image& current_image){
    Image image = current_image;
    Image rotated_image(image.height, image.width);

    for (int i = 0; i < image.width; ++i) {
        for (int j = 0; j < image.height; ++j) {
            for (int k = 0; k < image.channels; ++k) {
                rotated_image(image.height - 1 - j, i, k) = image(i, j, k);
            }
        }
    }
    current_image = rotated_image;
    return current_image;
}

// Function to rotate the image 180 degrees clockwise
Image rotate180DegreesClockwise(Image& current_image){
    Image image = current_image;
    Image rotated_image(image.width, image.height);

    for (int i = 0; i < image.width; ++i) {
        for (int j = 0; j < image.height; ++j) {
            for (int k = 0; k < image.channels; ++k) {
                rotated_image(image.width - 1 - i, image.height - 1 - j, k) = image(i, j, k);
            }
        }
    }

    current_image = rotated_image;
    return current_image;
}

// Function to rotate the image 270 degrees clockwise
Image rotate270DegreesClockwise(Image& current_image) {
    Image image = current_image;
    Image rotated_image(image.height, image.width);

    for (int i = 0; i < image.width; ++i) {
        for (int j = 0; j < image.height; ++j) {
            for (int k = 0; k < image.channels; ++k) {
                rotated_image(j, image.width - 1 - i, k) = image(i, j, k);
            }
        }
    }
    
    current_image = rotated_image;
    return current_image;
}

void RotateImage(Image& current_image){

        string choice;
    bool validChoice = false;

    while (!validChoice) {
        cout << "Select rotation angle: " << endl;
        cout << "1) 90 degrees clockwise" << endl;
        cout << "2) 180 degrees clockwise" << endl;
        cout << "3) 270 degrees clockwise" << endl;
        cout<< "Enter 1/2/3: ";
        cin >> choice;
        if (choice == "1" || choice == "2" || choice== "3") {
            validChoice = true;
        } 
        else {
            cout << "Error! Invalid choice\n";
        }
        }
    
        if(choice=="1"){
                rotate90DegreesClockwise(current_image);
        }
        else if(choice=="2"){
                rotate180DegreesClockwise(current_image);
        }
        else if(choice=="3"){
                rotate270DegreesClockwise(current_image);
        }

}


Image brightness_level(Image& current_image) {

    Image image = current_image;
    string choice;
    const float brightness_level = 50.0;
    bool valid_choice = false;

    while (!valid_choice) {
        cout << "Choose what you want:\n1) Lighten the image.\n2) Darken the image.\n\nEnter your choice: ";
        cin >> choice;
        if (choice == "1" || choice == "2") {
            valid_choice = true;
        } else {
            cout << "Error! Invalid choice\n\n";
        }
    }

    // Calculate the scale factor based on the chosen operation
    float scale_factor = 1.0;
    if (choice == "1") {
        scale_factor += brightness_level / 100.0; // Lighten the image
    } else {
        scale_factor -= brightness_level / 100.0; // Darken the image
    }

    for (int i = 0; i < image.width; ++i) {
        for (int j = 0; j < image.height; ++j) {
            for (int k = 0; k < image.channels; ++k) {
                // Adjust pixel value within the range [0, 255]
                image(i, j, k) = min(255, static_cast<int>(image(i, j, k) * scale_factor));
            }
        }
    }

    current_image = image;
    return current_image;
}


Image Crop(Image& current_image){

    Image image = current_image;
    int x,y,w,h;
    bool first_iteration = true; // a flag to show the error message

    do{
        if (!first_iteration) { // do not show the message during the first iteration
            cout << "\nError! Invalid dimensions. Please enter valid dimensions.\n" << endl;
        } else {
            first_iteration = false; // show the error message in the next iterations
        }

        //get the initial corner
        cout<<"enter the upper left corner of the part to keep as the starting point\n";
        cout<<"Enter the x coordinate: ";
        while (!(cin >> x)) { //check the validity of the input
            cout << "Invalid input. Please enter an integer for the x coordinate: ";
            cin.clear(); 
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        cout<<"Enter the y coordinate: ";
        while (!(cin >> y)) {
            cout << "Invalid input. Please enter an integer for the x coordinate: ";
            cin.clear(); 
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        // get the dimentions of the new image
        cout<< "enter the dimentions of the new image\n";
        cout<<"Enter the width: ";
        while (!(cin >> w)) {
            cout << "Invalid input. Please enter an integer for the x coordinate: ";
            cin.clear(); 
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        cout<<"Enter the height: ";
        while (!(cin >> h)) {
            cout << "Invalid input. Please enter an integer for the x coordinate: ";
            cin.clear(); 
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    } while (x + w > image.width || y + h > image.height); // make sure that we are not outside the bounds of the image.
        

    // initialize a new image with the inserted dimentions
    Image new_image(w, h);
    
    for (int i = 0; i < w; ++i) {
        for (int j = 0; j < h; ++j) {
            for (int k = 0; k < 3; ++k) {
                new_image(i, j, k) = image(i + x, j + y, k);
            }
        }
    }

    current_image = new_image;
    return current_image;
}


// map for some colors and its RGB values
map<string, vector<int>> colors = {
    {"white", {255, 255, 255}},
    {"black", {0, 0, 0}},
    {"red", {255, 0, 0}},
    {"green", {0, 255, 0}},
    {"blue", {0, 0, 255}},
    {"babyblue", {173, 216, 230}},
    {"pink", {255, 0, 255}},
    {"yellow", {255, 255, 0}},
    {"orange", {255, 165, 0}},
    {"grey", {124, 124, 124}},
    {"turquoise", {64, 224, 208}},
    {"purple", {128, 0, 128}}
};

// function to add simple frame to the image
Image SimpleFrame(Image& current_image) {
    Image image = current_image;
    string colorName;
    bool validColor = false;

    while (!validColor) {
        cout << "Choose the color for the frame from\n(white, black, grey, red, green, blue, babyblue, turquoise, yellow, orange, pink, purple): ";
        cin >> colorName;
          
        // making sure that the color chosen is in the map of colors 
        if (colors.find(colorName) != colors.end()) {
            validColor = true; 
        } 
        else {
            cout << "Invalid color choice. Please try again." << endl;
        }
    }

    int width = image.width;
    int height = image.height;

    // Calculate frame thickness as 2% of the image dimensions
    int frameThickness = min(width, height) * 0.02;

    // Get the RGB values of the chosen color from the map
    vector<int> frameColor = colors[colorName];

    // Add frame on the bounds of the image
    for (int i = 0; i < width; ++i) {
        for (int j = 0; j < height; ++j) {
            // Check if current pixel is on the bounds of the image
            if (i < frameThickness || i >= width - frameThickness || j < frameThickness || j >= height - frameThickness) {
                // Set pixel of the frame  to the chosen color
                image(i, j, 0) = frameColor[0];
                image(i, j, 1) = frameColor[1]; 
                image(i, j, 2) = frameColor[2]; 
            }
        }
    }

    current_image = image;
    return current_image;
}

// function to add a fancy frame to the image
Image FancyFrame(Image& current_image) {
    Image image = current_image;
    string colorName;
    bool validColor = false;

    while (!validColor) {

        cout << "Choose the color for the frame from\n(white, black, grey, red, green, blue, babyblue, turquoise, yellow, orange, pink, purple): ";
        cin >> colorName;

        // making sure that the color chosen is in the map of colors 
        if (colors.find(colorName) != colors.end()) {
            validColor = true; // Set flag to true to exit the loop
        } 
        else {
            cout << "Invalid color choice. Please try again." << endl;
        }
    }

    int width = image.width;
    int height = image.height;

    // Calculate frame thickness as 2.5% of the image dimensions
    int frameThickness = min(width, height) * 0.025;

    // Get the RGB values of the chosen color from the map 
    vector<int> frameColor = colors[colorName];

    // Add a frame around the image with gradient effect
    for (int i = 0; i < width; ++i) {
        for (int j = 0; j < height; ++j) {
            // Check if current pixel is on the bounds of the image
            if (i < frameThickness || i >= width - frameThickness || j < frameThickness || j >= height - frameThickness) {
                // Calculate distance to nearest edge
                int distanceToEdgeX = min(i, width - i - 1);
                int distanceToEdgeY = min(j, height - j - 1);
                int distanceToEdge = min(distanceToEdgeX, distanceToEdgeY);

                // Calculate color based on gradient
                double gradientFactor = static_cast<double>(distanceToEdge) / frameThickness;
                vector<int> pixelColor(3);
                for (int k = 0; k < 3; ++k) {
                    pixelColor[k] = frameColor[k] * (1.0 - gradientFactor) + colors["white"][k] * gradientFactor;
                }

                // Set the color of the pixel
                image(i, j, 0) = pixelColor[0];
                image(i, j, 1) = pixelColor[1];
                image(i, j, 2) = pixelColor[2]; 
            }
        }
    }

    current_image = image;
    return current_image;
}

void Frame(Image& current_image){
    string choice;
    bool validChoice = false;

    while (!validChoice) {
        cout << "Select a frame: " << endl;
        cout << "1) A simple one " << endl;
        cout << "2) A fancy one" << endl;
        cout<< "Enter 1/2/: ";
        cin >> choice;
        if (choice == "1" || choice == "2") {
            validChoice = true;
        } 
        else {
            cout << "Error! Invalid choice\n";
        }
        }
    
        if(choice=="1"){
                SimpleFrame(current_image);
        }
        else if(choice=="2"){
                FancyFrame(current_image);
        }


}


Image detectEdgesInImage(Image& current_image) {

    Image image = current_image;

    const int threshold = 118;

    // Convert the image to grayscale and black and white
    for (int i = 0; i < image.width; ++i) {
        for (int j = 0; j < image.height; ++j) {
            unsigned int avg = 0;
            for (int k = 0; k < 3; ++k) {
                avg += image(i, j, k);
            }
            avg /= 3;

            // Convert to grayscale
            image(i, j, 0) = avg;
            image(i, j, 1) = avg;
            image(i, j, 2) = avg;

            // Convert to black and white based on the threshold
            if (avg > threshold) {
                image(i, j, 0) = 255;
                image(i, j, 1) = 255;
                image(i, j, 2) = 255;
            } else {
                image(i, j, 0) = 0;
                image(i, j, 1) = 0;
                image(i, j, 2) = 0;
            }
        }
    }

    // Apply Roberts Cross operator for edge detection
    Image edges(image.width, image.height);
    for (int x = 0; x < image.width - 1; ++x) {
        for (int y = 0; y < image.height - 1; ++y) {

            // Calculate gradients using Roberts Cross operator
            int gradientX = abs(image(x, y, 0) - image(x + 1, y + 1, 0)); //fot the -ve sign
            int gradientY = abs(image(x + 1, y, 0) - image(x, y + 1, 0));

            // calculate the magnitude
            int magnitude = gradientX + gradientY;

            // compare the magnitude to the threshold
            if (magnitude > threshold) {
                edges(x, y, 0) = 0;
                edges(x, y, 1) = 0;
                edges(x, y, 2) = 0;
            } else {
                edges(x, y, 0) = 255;
                edges(x, y, 1) = 255;
                edges(x, y, 2) = 255;
            }
        }
    }
    
    current_image = edges;
    return current_image;
}


Image Resize(Image& current_image){
    Image image = current_image;
    string choice;
    float new_width, new_height , ratio , ratio1 , ratio2;

    cout << "\n1) Enter the new dimensions\n"
        << "2) Enter the ratio of reduction or increase\n"
        << "Enter your choice 1/2: ";
    cin >> choice;

    if (choice == "1") {

        cout << "\nEnter the new width: ";
        while (!(cin >> new_width) || new_width <= 0) {  // Check for valid integer input
            cout << "Invalid input. Please enter a valid integer: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        cout << "Enter the new height: ";
        while (!(cin >> new_height) || new_height <= 0) {
            cout << "Invalid input. Please enter a valid integer: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        // calculate the ratio of inc or dec
        ratio1 = new_width / image.width; 
        ratio2 = new_height / image.height;
        // check wether the ratio is reduction or increase
        if (ratio1>1 && ratio2>1 ){
            ratio >1;
        }
        else if (ratio1<1 && ratio2<1){
            ratio <1;
        }
    }

    else if (choice == "2") {
        cout << "\nEnter the ratio of reduction or increase 'e.g 0.5 / 0.7 / 1.5 /2': ";
        while (!(cin >> ratio) || ratio <= 0 ) { 
            cout << "Invalid input. Please enter a valid ratio: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        // calculate the new dimentions
        new_width = image.width * ratio;
        new_height = image.height * ratio;
    } 

    else {
        cout << "Error! Invalid choice" << endl;
        Resize(current_image);
        return current_image;
    }


    // intialize a new image with the new dimensions
    Image new_image(new_width, new_height);
    float old_width = image.width;
    float old_height = image.height;

    float i_ratio = old_width / new_width;
    float j_ratio = old_height / new_height;

    if (ratio < 1) { // Reduction
        for (int i = 0; i < new_width; ++i) {
            for (int j = 0; j < new_height; ++j) {
                for (int k = 0; k < 3; ++k) {
                    int new_i = round(i * i_ratio);
                    int new_j = round(j * j_ratio);
                    new_image(i, j, k) = image(new_i, new_j, k);
                }
            }
        }
    } 

    else if (ratio >1) { // Increase
        for (int i = 0; i < old_width; ++i) {
            for (int j = 0; j < old_height; ++j) {
                for (int k = 0; k < 3; ++k) {
                    int new_i = round(i / i_ratio);
                    int new_j = round(j / j_ratio);
                    new_image(new_i, new_j, k) = image(i, j, k);
                }
            }
        }
    }    

    else if (ratio1 > 1 && ratio2 < 1) { // Increase width, decrease height
        for (int i = 0; i < old_width; ++i) {
            for (int j = 0; j < new_height; ++j) {
                for (int k = 0; k < 3; ++k) {
                    int new_i = round(i / i_ratio);
                    int new_j = round(j * j_ratio);
                    if (new_i < new_width && new_j < new_height)
                        new_image(new_i, new_j, k) = image(i, j, k);
                }
            }
        }
    } 

    else if (ratio1 < 1 && ratio2 > 1) { // Decrease width, increase height
        for (int i = 0; i < new_width; ++i) {
            for (int j = 0; j < old_height; ++j) {
                for (int k = 0; k < 3; ++k) {
                    int new_i = round(i * i_ratio);
                    int new_j = round(j / j_ratio);
                    if (new_i < new_width && new_j < new_height)
                        new_image(new_i, new_j, k) = image(i, j, k);
                }
            }
        }
    }

    current_image = new_image;
    return current_image;
}


// function to add a blur effect to the image 
Image Blur(Image& current_image) {
    Image image = current_image;
    int width = image.width;
    int height = image.height;

    int radius;
    string radiusInput;
    bool validInput = false;

    while (!validInput) {
        cout << "Enter the radius for the blur effect(as the raduis increases the blur effect increases): ";
        cin >> radiusInput;

        // Check if the raduis is only digit
        validInput = true;
        for (char c : radiusInput) {
            if (!isdigit(c)) {
                validInput = false;
                cout << "Invalid input. Please enter a valid integer." << endl;
                break;
            }
        }

        // Convert the input to an integer if it's valid
        if (validInput) {
            radius = stoi(radiusInput);
            if (radius <= 0) {
                validInput = false;
                cout << "Invalid input. Please enter a positive integer." << endl;
            }
        }
    }

    int area = (2 * radius + 1) * (2 * radius + 1);

    Image newImage = image;

    // Apply box blur for each pixel in the image
    for (int x = 0; x < width; ++x) {
        for (int y = 0; y < height; ++y) {
            // Sum of pixels in the (2*radius+1) x (2*radius+1) neighborhood
            int sumRed = 0, sumGreen = 0, sumBlue = 0;

            // Iterate over the neighborhood pixels
            for (int dx = -radius; dx <= radius; ++dx) {
                for (int dy = -radius; dy <= radius; ++dy) {
                    // Get pixel value at (x + dx, y + dy)
                    int pixelX = min(max(x + dx, 0), width - 1); // make sure that the pixel within image bounds
                    int pixelY = min(max(y + dy, 0), height - 1); // make sure that the pixel within image bounds

                    // Get RGB values of the pixel
                    int red = image(pixelX, pixelY, 0);
                    int green = image(pixelX, pixelY, 1);
                    int blue = image(pixelX, pixelY, 2);

                    // Add RGB values to the sum
                    sumRed += red;
                    sumGreen += green;
                    sumBlue += blue;
                }
            }

            // Calculate the average RGB values
            int avgRed = sumRed / area;
            int avgGreen = sumGreen / area;
            int avgBlue = sumBlue / area;

            // Update the pixel in the new image with the averaged RGB values
            newImage(x, y, 0) = avgRed;
            newImage(x, y, 1) = avgGreen;
            newImage(x, y, 2) = avgBlue;
        }
    }

   current_image = newImage;
   return current_image;
}


Image tv_noise(Image& current_image){
    
    Image image = current_image;

    // Seed the random number generator with the current time
    srand(unsigned(time(NULL)));

    for (int i = 0; i < image.width; ++i) {
        for (int j = 0; j < image.height; ++j) {
            for (int k = 0; k < image.channels; ++k) {
                // Generate a random value between 0 and 30
                int random_value = rand() % 31;
                if (j % 2 == 0) {
                    // For even rows, subtract the random value from the pixel value
                    image(i, j, k) = max(0, static_cast<int>(image(i, j, k)) - random_value);
                } else {
                    // For odd rows, add the random value to the pixel value
                    image(i, j, k) = min(255, static_cast<int>(image(i, j, k)) + random_value);
                }
            }
        }
    }
    current_image = image;
    return current_image;
}


Image Infrared (Image& current_image){

    Image image = current_image;
    Image new_image(image.width, image.height);
    
    
    for (int i = 0; i < image.width; ++i) {
        for (int j = 0; j < image.height; ++j) {
            
                new_image(i, j, 0) = 255;
                new_image(i, j, 1) = 255-image(i, j, 1);
                new_image(i, j, 2) = 255-image(i, j, 2);
        }
    }

    current_image = new_image;
    return current_image;
}


Image Purple(Image& current_image) {

    Image image = current_image;
    for (int i = 0; i < image.width; ++i) {
        for (int j = 0; j < image.height; ++j) {
            // Increase blue channel 
            image(i, j, 2) = min(255, image(i, j, 2) + 40); 

            // Decrease red channel 
            image(i, j, 0) = max(0, image(i, j, 0) - 30); 

            // Decrease green channel
            image(i, j, 1) = max(0, image(i, j, 1) - 20); 
        }
    }

    current_image = image;
    return current_image;
}


int main(){
    string choice;
    // get the initial image
    string filename;
    cout << "Please enter the name of your image: ";
    cin >> filename;
    while (!std::filesystem::exists(filename)) {
    cout << "File does not exist. Please enter a valid filename: ";
    cin >> filename;
    }
    Image current_image(filename);

    //the main menu
    while(true){
        cout<<"\n0)  Load a new image\n"
            "1)  Filter 1: Grayscale Conversion\n"
            "2)  Filter 2: Black and White\n"
            "3)  Filter 3: Invert Image\n"
            "4)  Filter 4: Merge Images\n"
            "5)  Filter 5: Flip Image\n"
            "6)  Filter 6: Rotate Image\n"
            "7)  Filter 7: Darken and Lighten Image\n"
            "8)  Filter 8: Crop Image\n"
            "9)  Filter 9: Adding a Frame to the Picture\n"
            "10) Filter 10: Detect Image Edges\n"
            "11) Filter 11: Resizing Image\n"
            "12) Filter 12: Blur Image\n"
            "13) Filter 13: Tv noise \n"
            "14) Filter 14: Infrared \n"
            "15) Filter 15: Purple effect \n"
            "16) Save image \n"
            "17) Exit\n";

        cout<<"Enter your choice 1:18: ";
        cin>>choice;

        if(choice == "0"){
            current_image = loadImage(current_image, filename);
        }
        else if(choice == "1"){
            GrayScale_Image(current_image);
        }
        else if(choice == "2"){
            Black_and_white(current_image);
        }
        else if(choice == "3"){
            Invert_image(current_image);
        }
        else if(choice == "4"){
            MergeImages(current_image);
        }
        else if(choice == "5"){
            Flip(current_image);
        }
        else if(choice == "6"){
            RotateImage(current_image);
        }
        else if(choice == "7"){
            brightness_level(current_image);
        }
        else if(choice == "8"){
            Crop(current_image);
        }
        else if(choice == "9"){
            Frame(current_image);
        }
        else if(choice == "10"){
            detectEdgesInImage(current_image);
        }
        else if(choice == "11"){
            Resize(current_image);
        }
        else if(choice == "12"){
            Blur(current_image);
        }
        else if(choice == "13"){
            tv_noise(current_image);
        }
        else if(choice == "14"){
            Infrared(current_image);
        }
        else if(choice == "15"){
            Purple(current_image);
        }

        else if(choice == "16"){
            save_image(current_image, filename);
        }

        else if(choice == "17"){
            string choice1;
            // ask the user if he wanna save the image or not
            cout<<"\nDo you want to save your image before Exit ?\n"
                <<"1) yes\n2) No\nEnter 1/2: ";
            cin>>choice1;

            if (choice1 == "1"){
                save_image(current_image , filename);
            }
            else if (choice1 == "2"){
            }
            else{
                cout<<"Error! Invalid choice\n";
                continue;
            }

            cout<<"\n" <<"Exitting, Thanks for using this program "<<endl;
            break;
        }

        // check the validiy of the choice
        else {
            cout<<"Error,Please enter a valid choice."<<endl;
            continue;
        }
    }

    return 0;
}