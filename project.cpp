#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cmath>
#include <cstdlib>  // for rand()
#include <ctime>    // for time()

class Logger {
    std::ofstream logfile;
public:
    Logger(std::string filename = "log.txt") {
        logfile.open(filename, std::ios::app); // append mode
    }


    void log(std::string message) {
        if (logfile.is_open()) {
            // timestamp
            std::time_t now = std::time(nullptr);
            char buf[80];
            std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", std::localtime(&now));
            logfile << "[" << buf << "] " << message << "\n";
        }
    }
};

class UserInfo{
    public:
    std:: string u_name;
    std:: string password;

};
class FileInfo: public UserInfo{
    std:: string f_name;
    std:: string key; //remember to convert to int after extracting from csv in case of caesar
    std:: string enc_f;
    std::string dec_f;
    std:: string algo;
    std:: string que;
    std::string ans;
    public:
    FileInfo(std::string un, std::string pw,std::string fn,std::string k,std::string enc,std::string dec,std::string al,std::string q,std::string a){
        u_name=un;
        password=pw;
        f_name=fn;
        key=k;
        enc_f=enc;
        dec_f=dec;
        algo=al;
        que=q;
        ans=a;
    }
    void LoadtoCSV(){
        std::ofstream ofile("data.csv", std::ios::app);
        ofile<<u_name<<','
        <<password<<','
        <<f_name<<','
        <<key<<','
        <<enc_f<<','
        <<dec_f<<','
        <<que<<','
        <<ans<<','
        <<algo<<'\n';
        ofile.close();

    }

};
class Caesar{
    int shift;
    public:
    Caesar(int s) {
        shift = ((s%26)+26)%26; 
    }
    std:: string Encrypt(std::string text){
        std::string enc_text = "";
        for (int i = 0; i < text.size(); i++){
            if(text[i]>=65 && text[i]<=90){
                char enc_c = 'A' + (text[i]-'A'+shift)%26;
                enc_text+= enc_c;

            }
            else if (text[i]>=97 && text[i]<=122){
                char enc_c = 'a' + (text[i]-'a'+shift)%26;
                enc_text+= enc_c;             
            }
            else{
                enc_text+= text[i];
            }
        }
        return (enc_text);
    }
    std:: string Decrypt(std::string text){
        std:: string dec_text = "";
        for (int i = 0; i < text.size(); i++){
            if(text[i]>=65 && text[i]<=90){
                char dec_c = 'A' + (text[i] - 'A'- shift + 26) % 26;
                dec_text+= dec_c;

            }
            else if (text[i]>=97 && text[i]<=122){
                char dec_c = 'a' + (text[i] - 'a'- shift + 26) % 26;
                dec_text+= dec_c;             
            }
            else{
                dec_text+= text[i];
            }
            
        }
        return dec_text;
    }
};
class Vignere{
    std:: string key="";
    public:
    Vignere(std:: string k){
        for (int i = 0; i<k.size();i++){
            if(std::isalpha(k[i])){
                key+=k[i];
            }
        }
    }
    std::string Encrypt(std::string text){
        std:: string enc_text = "";
        int n = 0; 
        for (int i = 0; i < text.size(); i++){
            if(text[i]>=65 && text[i]<=90){
                char enc_c = 'A' + ((text[i]-'A') + ((std::tolower(key[n%key.size()])-'a')))%26;
                enc_text+=enc_c;
                n++;

            }
            else if (text[i]>=97 && text[i]<=122){
                char enc_c = 'a' + (((text[i]-'a') + (std::tolower(key[n%key.size()])-'a')))%26;
                enc_text+=enc_c;  
                n++;         
            }
            else{
                enc_text+= text[i];
                
            }
        }
        return enc_text;
    }
    std::string Decrypt(std::string text){
        std::string dec_text;
        int n=0;
        for (int i=0; i<text.size(); i++){
            if(text[i]>=65 && text[i]<=90){
                char dec_c = 'A'+((text[i]-'A')-(std::tolower(key[n%key.size()])-'a')+26)%26;
                dec_text+=dec_c;
                n++;
            }
            else if (text[i]>=97 && text[i]<=122){
                char dec_c = 'a'+((text[i]-'a')-(std::tolower(key[n%key.size()])-'a')+26)%26;
                dec_text+=dec_c;
                n++;
            }
            else{
                dec_text+=text[i];
            }
        }
        return dec_text;
    }
};

class Zigzag {
    int rows, cols;

public:
    Zigzag(int textLength) {
        rows = std::floor(std::sqrt(textLength));
        if (rows == 0) rows = 1; 
        cols = std::ceil((double)textLength / rows);
    }

    // Encryption
    std::string Encrypt(const std::string& text) {
        std::vector<std::vector<char> > matrix(rows, std::vector<char>(cols, '_'));
        int k = 0;

        // Fill matrix row by row
        for (int i = 0; i < rows && k < text.size(); i++) {
            for (int j = 0; j < cols && k < text.size(); j++) {
                matrix[i][j] = text[k++];
            }
        }

        // Zig-zag traversal
        std::string enc_text = "";
        for (int diag = 0; diag < rows + cols - 1; diag++) {
            if (diag % 2 == 0) {
                int r = std::min(diag, rows - 1);
                int c = diag - r;
                while (r >= 0 && c < cols) {
                    enc_text += matrix[r][c];
                    r--; c++;
                }
            } else {
                int c = std::min(diag, cols - 1);
                int r = diag - c;
                while (c >= 0 && r < rows) {
                    enc_text += matrix[r][c];
                    r++; c--;
                }
            }
        }
        return enc_text;
    }

    // Decryption
    std::string Decrypt(const std::string& cipherText) {
        std::vector<std::vector<char> > matrix(rows, std::vector<char>(cols, '_'));
        int k = 0;

        // Fill matrix in zig-zag order
        for (int diag = 0; diag < rows + cols - 1; diag++) {
            if (diag % 2 == 0) {
                int r = std::min(diag, rows - 1);
                int c = diag - r;
                while (r >= 0 && c < cols && k < cipherText.size()) {
                    matrix[r][c] = cipherText[k++];
                    r--; c++;
                }
            } else {
                int c = std::min(diag, cols - 1);
                int r = diag - c;
                while (c >= 0 && r < rows && k < cipherText.size()) {
                    matrix[r][c] = cipherText[k++];
                    r++; c--;
                }
            }
        }

        // Read row by row
        std::string dec_text = "";
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (matrix[i][j] != '_') // skip padding
                    dec_text += matrix[i][j];
            }
        }
        return dec_text;
    }
};

class XOR {
    int key; 


public:
XOR(int k){
    key = k;
}

//encryption 
std::string Encrypt(const std::string text) {
    std::string enc_text = "";
    for (int i=0; i < text.size(); i++) {
        enc_text += text[i] ^ key; //xor each char w key
    }
    return enc_text;
}

//decryption
std::string Decrypt(const std::string text){
    std::string dec_text = "";
    for (int i = 0; i < text.size(); i++) {
        dec_text += text[i] ^ key;
    
    }
    return dec_text;
}
    
};

struct Row{
    std::string values[9];
};
Row InfoCSV(std::string uname){
    std::ifstream ifile("data.csv");
    std::string line;
    Row r = {};

    while(getline(ifile,line)){
        int c = 0;
        std:: string el="";
        for (int i =0; i<line.size(); i++){
            if(line[i]!=','){
                el+=line[i];
            }
            else{
                r.values[c]=el;
                c+=1;
                el="";
            }
        }
        if (c<9){
            r.values[c] = el;
        }
        if (r.values[0]==uname){
            return r;
        }
        else{
            continue;
        }
            
    }
    Row empty={};
        return empty; 
}
void Forgot(Row row){
    Logger logger("log.txt");
    std::string ans;
    std:: cout<< "**********ANSWER QUESTION YOU HAD SET WHILE ENCRYPTING**********\n";
    std:: cout<<row.values[6]<<'\n';
    std:: getline(std::cin,ans);
    if(ans == row.values[7]){
        std:: cout<< "Your username is "<<row.values[0]<<" and password is "<<row.values[1]<<'\n';
        logger.log("Password recovery success for user: " + row.values[0]);
    }
    else{
        std:: cout<< "That is incorrect. Your file has been locked. Kindly Encrypt again, if necessary.\n";
        logger.log("Password recovery failed for user: " + row.values[0]);
    }


}
void DecryptFile(Row r){
    Logger logger("log.txt");
    logger.log("Decrypting file: " + r.values[4] + " using " + r.values[8]);
    logger.log("Decrypted output file: " + r.values[5]);

    std::ifstream ifile(r.values[4]);
    std::string line,enc_text="",dec_text;
    while (std::getline(ifile,line)){
        enc_text+=line+'\n';
    }
    ifile.close();
    if(r.values[8]=="Caesar"){
        std::ofstream ofile(r.values[5]);
        int s = std::stoi(r.values[3]);
        Caesar cipher(s);
        dec_text = cipher.Decrypt(enc_text);
        ofile<<dec_text;
        ofile.close();    
    }
    else if(r.values[8]=="Vignere"){
        std::ofstream ofile(r.values[5]);
        Vignere cipher(r.values[3]);
        dec_text = cipher.Decrypt(enc_text);
        ofile<<dec_text;
        ofile.close();   
    }
    else if(r.values[8]=="Zigzag"){
        std::ofstream ofile(r.values[5]);
        Zigzag cipher(enc_text.size());
        dec_text = cipher.Decrypt(enc_text);
        ofile<<dec_text;
        ofile.close();
    }
    else {
        std::ofstream ofile(r.values[5]);
        int k = std::stoi(r.values[3]);
        XOR cipher(k);
        dec_text = cipher.Decrypt(enc_text);
        ofile<<dec_text;
        ofile.close();
    }   
}
void DecryptFileMenu(){

    std::string name;
    int choice;
    std::string password;
    while (true){
        std::cout<<"1. Enter your username\n2. Forgot Username\n";
        std::cout<<"Enter your choice:";
        std::cin>>choice;
        std::cin.ignore(1000,'\n');
        if (choice == 1){
            std:: cout<< "Enter your username: ";
            std:: getline(std::cin,name);
            Row row = InfoCSV(name);
            if (row.values[0].empty()){
                std:: cout<< "Username not found.\n";
                break;
            }
            else{
                int choice_p;
                std:: cout<< "1. Enter your password\n2. Forgot password\n";
                std:: cout<<"Enter your choice: ";
                std::cin>>choice_p;
                std::cin.ignore(1000,'\n');
                if(choice_p ==1){
                    std:: cout<< "Enter your password: ";
            
                    std::getline(std::cin,password);
                    if (password==row.values[1]){
                        DecryptFile(row);
                        std::cout<<"Your file has been decrypted. The Decrypted file is "<<row.values[5]<<'\n';
                        break;
                    }
                    else{
                        std::cout<< "Incorrect password\n";
                        
                    }
                }
                else if(choice_p == 2){
                    Forgot(row);
                    break;
                }
                else{
                    std:: cout<< "Invalid choice\n";
                    break;
                }
            }
        }
        else if(choice == 2){
            std::cout<< "Your file has been locked. You must encrypt and set a username again.\n";
            break;
        }
        else{
            std::cout<<"Invalid choice\n";
            break;
        }
    }
    

}
int AlgPick();
void EncryptFileMenu() {
    Logger logger("log.txt");
    //user setup
    std::string username, password;
    std::cout << "Enter a username: " ;
    std::cin.ignore();
    std::getline(std::cin, username);

    std::cout << "Set a password (case-sensitive): ";
    std::getline(std::cin, password);

    const std::string questions[5] = {
        "What is your favorite color? ",
        "What is your dream travel destination? ",
        "Who is your best friend? ",
        "What is your favorite season? ",
        "What city were you born in? "
    };

    std::cout << " \nChoose a security question (your answer will be case-sensitive):\n ";
    for (int i = 0; i < 5; i++) {
        std::cout << (i+1) << ". " << questions[i] << "\n";
    }

    int qChoice = 0;
    while (qChoice < 1 || qChoice > 5) {
        std::cout << "Enter your choice (1-5): ";
        std::cin >> qChoice;
        std::cin.ignore(); // clear leftover newline
        if (qChoice < 1 || qChoice > 5) {
            std::cout << " Invalid choice. Please enter a number between 1 and 5.\n ";
        }
    }

    std::string answer;
    std::cout << questions[qChoice-1] << "\n";
    std::cout << " Enter your answer (case-sensitive): ";
    std::getline(std::cin, answer);
    
    //file input
    std::string filename;
    std::string fileContent;

    while (true) {
        std::cout << " Enter the filename you want to encrypt (e.g., text.txt): ";
        std::getline(std::cin, filename);

        if (filename.empty()) {
            std::cout << " Filename cannot be empty. Please try again.\n ";
            continue;
        }

        std::ifstream infile(filename);
        if (!infile) {
            std::cout << " File not found. Please try again.\n ";
            continue;
        }

        std::string line;
        fileContent.clear();
        while (std::getline(infile, line)) {
            fileContent += line + "\n";
        }
        infile.close();

        std::cout << " File loaded successfully.\n ";
        logger.log("File loaded: " + filename);
        break; 
    }

    //algo choice
    int alg = AlgPick();          
    std::string keyStr = "-";     
    std::string algoName;         
    std::string enc_text;         
   
    if (alg == 1) {
        //caesar
        algoName = "Caesar";
        int s;
        std::cout << " Enter Caesar shift (int): ";
        std::cin >> s;
        std::cin.ignore(); 
        Caesar cipher(s);
        enc_text = cipher.Encrypt(fileContent);
        keyStr = std::to_string(s);
    }
    else if (alg == 2) {
        //vigenere
        algoName = "Vignere";
        std::string k;
        std::cout << " Enter Vigenere key (string): ";
        std::cin >> k;     
        std::cin.ignore(); 
        Vignere cipher(k);
        enc_text = cipher.Encrypt(fileContent);
        keyStr = k;
    }
    else if (alg == 3) {
        //zigzag (no key)
        algoName = "Zigzag";
        Zigzag cipher((int)fileContent.size());
        enc_text = cipher.Encrypt(fileContent);
        keyStr = "-";
    }
    else if (alg == 4) {
        //XOR
        algoName = "XOR";
        int k;
        std::cout << " Enter XOR key (int): ";
        std::cin >> k;
        std::cin.ignore(); 
        XOR cipher(k);
        enc_text = cipher.Encrypt(fileContent);
        keyStr = std::to_string(k);
    }
    else {
        std::cout << " Invalid algorithm number.\n ";
        return;
    }

    std::cout << " Encryption completed ";

    //output
    //build new filenames for enc and dec versions
    std::string encFilename = filename + ".enc";
    std::string decFilename = filename + ".dec";

    std::ofstream encFile(encFilename);
    encFile << enc_text;
    encFile.close();  
    logger.log("Encryption algorithm used: " + algoName);
    logger.log("Encrypted file written: " + encFilename);

    FileInfo f(username, password, filename, keyStr, encFilename, decFilename, algoName, questions[qChoice-1], answer);
    std::cout<<algoName<<'\n';
    f.LoadtoCSV();

}
// Random number generator
int RandomAlg() {
    srand(time(0));           // seed random generator w current time
    return rand() % 4 + 1;    //(for 1,2,3,4)
}

int AlgPick() {
    int choice;
    int alg_choice;

    while (true) {
        std::cout << "1. Choose an algorithm\n2. Randomly generate an algorithm\n";
        std::cout << "Enter your choice: ";
        std::cin >> choice;

        if (choice == 1) {
            std::cout << "CHOOSE ALGORITHM:\n";
            std::cout << "1. Caesar\n2. Vigenere\n3. Zig Zag\n4. XOR\n";
            std::cout << "Enter your choice (1-4): ";
            std::cin >> alg_choice;

            if (alg_choice >= 1 && alg_choice <= 4) {
                std::cout << "You selected algorithm number: " << alg_choice << "\n";
                break;
            } else {
                std::cout << "Invalid algorithm choice. Try again.\n";
            }
        }
        else if (choice == 2) {
            alg_choice = RandomAlg();
            break;
        }
        else {
            std::cout << "Invalid choice. Try again.\n";
        }
    }
    return alg_choice;
}

void EncDecText(){
    std:: string text;
    std::string enc_text;
    std::string dec_text;
    std:: cout << "Enter your text:";
    std::cin.ignore(1000,'\n');
    std::getline(std::cin, text);
    int alg = AlgPick();
    if(alg == 1){
        int s;
        std::cout<< "**********USING CAESAR ALGORITHM**********\n";
        std:: cout<< "Enter shift (int):";
        std:: cin >> s;
        Caesar cipher(s);
        enc_text = cipher.Encrypt(text);
        dec_text = cipher.Decrypt(enc_text);
        std:: cout<< "Text entered: "<<text<<'\n';
        std:: cout<< "Encrypted text: "<<enc_text<<'\n';
        std:: cout<< "Decrypted text: "<<dec_text<<'\n';
    }
    else if(alg == 2){
        std::string key;
        std::cout<< "**********USING VIGNERE ALGORITHM**********\n";
        std:: cout<< "Enter key (string):";
        std::cin.ignore();
        std::getline(std::cin,key);
        Vignere cipher(key);
        enc_text = cipher.Encrypt(text);
        dec_text = cipher.Decrypt(enc_text);
        std:: cout<< "Text entered: "<<text<<'\n';
        std:: cout<< "Encrypted text: "<<enc_text<<'\n';
        std:: cout<< "Decrypted text: "<<dec_text<<'\n';
    }
    else if(alg == 3){
        std::cout<< "**********USING ZIGZAG ALGORITHM**********\n";
        Zigzag cipher(text.size());
        enc_text = cipher.Encrypt(text);
        dec_text = cipher.Decrypt(enc_text);
        std:: cout<< "Text entered: "<<text<<'\n';
        std:: cout<< "Encrypted text: "<<enc_text<<'\n';
        std:: cout<< "Decrypted text: "<<dec_text<<'\n';

    }
    else if (alg == 4){
        int k;
        std:: cout<< "**********USING XOR ALGORITHM**********\n";
        std:: cout<< "Enter key (int):";
        std:: cin >> k;
        XOR cipher(k);
        enc_text = cipher.Encrypt(text);
        dec_text = cipher.Decrypt(enc_text);
        std:: cout<< "Text entered: "<<text<<'\n';
        std:: cout<< "Encrypted text: "<<enc_text<<'\n';
        std:: cout<< "Decrypted text: "<<dec_text<<'\n';
        

    }
    else{
        std:: cout<< "Invalid choice.\n";

    }

}
void InfoDump(){
    std:: cout<< "********************Caesar Cipher********************\n* Shifts each letter by a fixed number.\n* For example, with a shift of 3, A becomes D, B becomes E. Simple substitution, relatively easy to break.\n\n";

    std:: cout<< "********************Vigenère Cipher********************\n*Uses a keyword to decide the shift for each letter.\n*Each letter of the keyword corresponds to a shift value.\n*Example: with keyword KEY, the first letter of the text is shifted by K (10), the second by E (4), third by Y (24), then repeats.\n*Harder to crack than Caesar.\n\n";
    std:: cout<< "********************Zigzag Cipher********************\n* A transposition cipher that arranges text into rows and columns like a grid.\n* The letters are then read diagonally in a zigzag manner instead of left to right.\n* Example: HELLOWORLD placed in rows is read diagonally to create scrambled text.\n* This does not change the letters themselves, only their positions.\n* It focuses on confusing the order of characters rather than substituting them.\n\n";
    std:: cout<< "********************XOR Cipher********************\n* Applies the XOR (exclusive OR) bitwise operation between each character and a key.\n* Encrypting and then applying XOR again with the same key restores the original text.\n* Example: 'A' (65) XOR 12 = 77; then 77 XOR 12 = 65 ('A').\n\n";
}
int main(){
    
    //Heading
    std::cout << "********************************************\n";
    std:: cout << "PJ&PUR'S ENCRYPTION & DECRYPTION STATION :o\n";
    std:: cout << "********************************************\n";

    //Menu items in an array; makes the program easier to understand
    std::string menu[] = {"1. Encrypt a text file\n",
        "2. Decrypt encrypted text file\n", 
        "3. Encrypt and decrypt text of your choice\n",
        "4. Information on the encrypting algorithms we use\n",
        "5. Exit menu\n"};

    //MENU
    while (true){
        int choice;
        std::cout << "********************************************\n";
        std:: cout << "MENU:\n" << menu[0] << menu[1] << menu[2] << menu[3] << menu[4]<<'\n';
        std::cout << "********************************************\n";
        std:: cout << "Enter your choice:";
        std :: cin >> choice;

        if (choice == 1){
            EncryptFileMenu();
        }
        else if (choice == 2){
            DecryptFileMenu();
        }
        else if (choice == 3){
            EncDecText();
        }
        else if (choice == 4){
            InfoDump();
        }
        else if (choice == 5){
            break;
        }
        else {
            std:: cout << "Invalid choice.\n";
        }
    }
}