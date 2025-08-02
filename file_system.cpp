#include <bits/stdc++.h>
#include <filesystem>
using namespace std;
namespace fs = std::filesystem;

class VersionedFile
{
public:
    std::string fileName;
    std::vector<std::string> versions;

    VersionedFile(const std::string &name) : fileName(name)
    {
        saveVersion();
    }

    void saveVersion()
    {
        std::ifstream file(fileName);
        if (file)
        {
            std::string content((std::istreambuf_iterator<char>(file)),
                                std::istreambuf_iterator<char>());
            versions.push_back(content);
        }
    }

    void revertToVersion(int version)
    {
        if (version < 0 || version >= versions.size())
        {
            std::cerr << "Invalid version number." << std::endl;
            return;
        }

        // Save the current version before reverting
        saveVersion();

        std::ofstream file(fileName);
        if (file)
        {
            file << versions[version];
            file.close();
            std::cout << "File reverted to version " << version << " successfully!" << std::endl;
        }
        else
        {
            std::cerr << "Failed to open file." << std::endl;
        }
    }

    void showVersions()
    {
        std::cout << "Available versions for " << fileName << ":" << std::endl;
        for (int i = 0; i < versions.size(); ++i)
        {
            std::cout << "Version " << i << ": " << versions[i] << std::endl;
        }
    }

    void rename(const std::string &newName)
    {
        fileName = newName;
    }
};

class FileManager
{
private:
    std::unordered_map<std::string, VersionedFile *> versionedFiles;

public:
    void createFile()
    {
        std::string fileName;
        std::cout << "Enter the name of the file to create: ";
        std::getline(std::cin, fileName);

        if (fs::exists(fileName))
        {
            std::cerr << "Cannot create file. A file with this name already exists." << std::endl;
            return;
        }

        std::ofstream file(fileName);
        if (file)
        {
            std::cout << "Enter text to write to the file (press Enter twice to finish):" << std::endl;
            std::string content, line;
            while (std::getline(std::cin, line) && !line.empty())
            {
                content += line + "\n";
            }
            file << content;
            file.close();
            versionedFiles[fileName] = new VersionedFile(fileName);
            std::cout << "File created and saved successfully!" << std::endl;
        }
        else
        {
            std::cerr << "Failed to create file." << std::endl;
        }
    }

    void updateFile()
    {
        std::string fileName;
        std::cout << "Enter the name of the file to update: ";
        std::getline(std::cin, fileName);

        std::ofstream file(fileName, std::ios::app);
        if (file)
        {
            std::cout << "Enter text to append to the file (press Enter twice to finish):" << std::endl;
            std::string content, line;
            while (std::getline(std::cin, line) && !line.empty())
            {
                content += line + "\n";
            }
            file << content;
            file.close();

            if (versionedFiles.find(fileName) == versionedFiles.end())
            {
                versionedFiles[fileName] = new VersionedFile(fileName);
            }
            else
            {
                versionedFiles[fileName]->saveVersion();
            }

            std::cout << "File updated successfully!" << std::endl;
        }
        else
        {
            std::cerr << "Failed to open file." << std::endl;
        }
    }

    void revertFile()
    {
        std::string fileName;
        std::cout << "Enter the name of the file to revert: ";
        std::getline(std::cin, fileName);

        if (versionedFiles.find(fileName) == versionedFiles.end())
        {
            std::cerr << "No versions available for this file." << std::endl;
            return;
        }

        VersionedFile *vFile = versionedFiles[fileName];
        vFile->showVersions();

        int version;
        std::cout << "Enter the version number to revert to: ";
        std::cin >> version;
        std::cin.ignore(); // Ignore the newline character after version input
        vFile->revertToVersion(version);
    }

    void deleteFile()
    {
        std::string fileName;
        std::cout << "Enter the name of the file to delete: ";
        std::getline(std::cin, fileName);

        if (fs::remove(fileName))
        {
            versionedFiles.erase(fileName); // Remove versions if file is deleted
            std::cout << "File deleted successfully!" << std::endl;
        }
        else
        {
            std::cerr << "Failed to delete file. File may not exist." << std::endl;
        }
    }

    void readFile()
    {
        std::string fileName;
        std::cout << "Enter the name of the file to read: ";
        std::getline(std::cin, fileName);

        std::ifstream file(fileName);
        if (file)
        {
            std::cout << "Contents of the file:" << std::endl;
            std::string line;
            while (std::getline(file, line))
            {
                std::cout << line << std::endl;
            }
            file.close();
        }
        else
        {
            std::cerr << "Failed to open file. File may not exist." << std::endl;
        }
    }

    void viewAllFiles()
    {
        std::cout << "List of all files in the current directory:" << std::endl;
        for (const auto &entry : fs::directory_iterator(fs::current_path()))
        {
            if (fs::is_regular_file(entry))
            {
                std::cout << entry.path().filename().string() << std::endl;
            }
        }
    }

    void renameFile()
    {
        std::string oldName, newName;
        std::cout << "Enter the current name of the file: ";
        std::getline(std::cin, oldName);

        if (fs::exists(oldName))
        {
            std::cout << "Enter the new name for the file: ";
            std::getline(std::cin, newName);

            if (fs::exists(newName))
            {
                std::cerr << "Cannot rename file. A file with the new name already exists." << std::endl;
                return;
            }

            fs::rename(oldName, newName);
            std::cout << "File renamed successfully!" << std::endl;

            // Update the versioned file records
            if (versionedFiles.find(oldName) != versionedFiles.end())
            {
                versionedFiles[newName] = versionedFiles[oldName];
                versionedFiles[newName]->rename(newName);
                versionedFiles.erase(oldName);
            }
        }
        else
        {
            std::cerr << "File not found." << std::endl;
        }
    }

    void copyFile()
    {
        std::string sourceFileName, destinationPath;
        std::cout << "Enter the name of the file to copy: ";
        std::getline(std::cin, sourceFileName);

        if (!fs::exists(sourceFileName))
        {
            std::cerr << "Source file does not exist." << std::endl;
            return;
        }

        std::cout << "Enter the destination path: ";
        std::getline(std::cin, destinationPath);

        fs::path destination = fs::path(destinationPath) / fs::path(sourceFileName).filename();
        try
        {
            fs::copy(sourceFileName, destination);
            std::cout << "File copied successfully!" << std::endl;
        }
        catch (const fs::filesystem_error &e)
        {
            std::cerr << "Failed to copy file: " << e.what() << std::endl;
        }
    }

    void moveFile()
    {
        std::string sourceFileName, destinationPath;
        std::cout << "Enter the name of the file to move: ";
        std::getline(std::cin, sourceFileName);

        if (!fs::exists(sourceFileName))
        {
            std::cerr << "Source file does not exist." << std::endl;
            return;
        }

        std::cout << "Enter the destination path: ";
        std::getline(std::cin, destinationPath);

        fs::path destination = fs::path(destinationPath) / fs::path(sourceFileName).filename();
        try
        {
            fs::rename(sourceFileName, destination);
            std::cout << "File moved successfully!" << std::endl;
        }
        catch (const fs::filesystem_error &e)
        {
            std::cerr << "Failed to move file: " << e.what() << std::endl;
        }
    }
};
int main()
{
    FileManager fm;
    while (true)
    {
        std::cout << "\nChoose an option:\n";
        std::cout << "1. Create File\n";
        std::cout << "2. Update File\n";
        std::cout << "3. Delete File\n";
        std::cout << "4. Read File\n";
        std::cout << "5. View All Files\n";
        std::cout << "6. Revert File to Previous Version\n";
        std::cout << "7. Rename File\n";
        std::cout << "8. Copy File\n";
        std::cout << "9. Move File\n";
        std::cout << "10. Exit\n";
        std::cout << "Enter your choice: ";

        int choice;
        std::cin >> choice;
        std::cin.ignore(); // To ignore the newline character after entering the choice

        switch (choice)
        {
        case 1:
            fm.createFile();
            break;
        case 2:
            fm.updateFile();
            break;
        case 3:
            fm.deleteFile();
            break;
        case 4:
            fm.readFile();
            break;
        case 5:
            fm.viewAllFiles();
            break;
        case 6:
            fm.revertFile();
            break;
        case 7:
            fm.renameFile();
            break;
        case 8:
            fm.copyFile();
            break;
        case 9:
            fm.moveFile();
            break;
        case 10:
            std::cout << "Exiting..." << std::endl;
            return 0;
        default:
            std::cout << "Invalid choice. Please try again." << std::endl;
            break;
        }
    }
}
