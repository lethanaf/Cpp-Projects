#include <filesystem>
#include <iostream>
using namespace std;
namespace fs = std::filesystem;

void createDirectory(const std::string &path);
void readDirectory(const std::string &path);
void updateDirectory(const std::string &oldPath, const std::string &newPath);
void deleteDirectory(const std::string &path);

int main()
{
    while (true)
    {
        cout << "Choose an option: " << endl;
        cout << "1: Create Directory\n";
        cout << "2: Read Directory\n";
        cout << "3: Update Directory\n";
        cout << "4: Delete Directory\n";
        cout << "5: Exit\n";
        cout << "Enter your choice: ";
        int choice;
        cin >> choice;
        cin.ignore();
        string name;
        string oldName, newName;
        switch (choice)
        {
        case 1:
            cout << "Enter directory name: ";
            getline(cin, name);
            createDirectory(name);
            break;
        case 2:
            cout << "Enter directory name to read: ";
            getline(cin, name);
            readDirectory(name);
            break;
        case 3:
            cout << "Enter current directory name: ";
            getline(cin, oldName);
            if (!fs::exists(oldName))
            {
                cout << "Directory does not exists" << endl;
                return 0;
            }
            cout << "Enter new name for directory: ";
            getline(cin, newName);
            updateDirectory(oldName, newName);
            break;
        case 4:
            cout << "Enter directory name to remove: ";
            getline(cin, name);
            deleteDirectory(name);
            break;
        case 5:
            cout << "Exiting..." << endl;
            return 0;
        default:
            cout << "INVALID CHOICE" << endl;
            break;
        }
    }
    return 0;
}

void createDirectory(const std::string &path)
{
    if (fs::create_directory(path))
    {
        std::cout << "Directory created successfully." << std::endl;
    }
    else
    {
        std::cerr << "Failed to create directory or directory already exists." << std::endl;
    }
}

void readDirectory(const std::string &path)
{
    if (fs::exists(path) && fs::is_directory(path))
    {
        for (const auto &entry : fs::directory_iterator(path))
        {
            std::cout << entry.path().filename().string() << std::endl;
        }
    }
    else
    {
        std::cerr << "Directory does not exist." << std::endl;
    }
}

void updateDirectory(const std::string &oldPath, const std::string &newPath)
{
    try
    {
        fs::rename(oldPath, newPath);
        std::cout << "Directory renamed successfully." << std::endl;
    }
    catch (const fs::filesystem_error &e)
    {
        std::cerr << "Error renaming directory: " << e.what() << std::endl;
    }
}

void deleteDirectory(const std::string &path)
{
    try
    {
        if (fs::is_directory(path))
        {
            fs::remove_all(path);
            std::cout << "Directory and its contents removed successfully." << std::endl;
        }
        else
        {
            std::cerr << "Path is not a directory or does not exist." << std::endl;
        }
    }
    catch (const fs::filesystem_error &e)
    {
        std::cerr << "Error deleting directory: " << e.what() << std::endl;
    }
}
