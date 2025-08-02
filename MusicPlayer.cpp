#include <bits/stdc++.h>
using namespace std;

class Song
{
private:
    std::string name;
    double length; // in minutes
    std::string copyright;
    std::string singer;
    std::string content;

public:
    Song() : length(0.0) {}

    Song(const std::string &name, double length, const std::string &copyright,
         const std::string &singer, const std::string &content)
        : name(name), length(length), copyright(copyright),
          singer(singer), content(content) {}

    std::string getName() const { return name; }
    double getLength() const { return length; }
    std::string getCopyright() const { return copyright; }
    std::string getSinger() const { return singer; }
    std::string getContent() const { return content; }

    void display() const
    {
        std::cout << "Song: " << name << ", Length: " << length
                  << " mins, Singer: " << singer << "\n";
        std::cout << "Content: " << content << "\n";
    }
};

class Playlist
{
private:
    std::unordered_map<std::string, Song> songs;

public:
    void addSong(const Song &song)
    {
        songs[song.getName()] = song;
    }

    void removeSong(const std::string &songName)
    {
        songs.erase(songName);
    }

    Song *getSong(const std::string &songName)
    {
        if (songs.find(songName) != songs.end())
        {
            return &songs[songName];
        }
        return nullptr;
    }

    void displaySongs() const
    {
        if (songs.empty())
        {
            std::cout << "No songs in the playlist.\n";
            return;
        }
        for (const auto &pair : songs)
        {
            pair.second.display();
        }
    }
};

class MP3Player
{
private:
    Playlist mainPlaylist;
    std::unordered_map<std::string, Playlist> playlists;

public:
    void createPlaylist(const std::string &name)
    {
        playlists[name] = Playlist();
    }

    void addSongToPlaylist(const std::string &playlistName, const Song &song)
    {
        if (playlists.find(playlistName) != playlists.end())
        {
            playlists[playlistName].addSong(song);
        }
        else
        {
            std::cout << "Playlist not found.\n";
        }
    }

    void removeSongFromPlaylist(const std::string &playlistName, const std::string &songName)
    {
        if (playlists.find(playlistName) != playlists.end())
        {
            playlists[playlistName].removeSong(songName);
        }
        else
        {
            std::cout << "Playlist not found.\n";
        }
    }

    void playSong(const std::string &playlistName, const std::string &songName)
    {
        if (playlists.find(playlistName) != playlists.end())
        {
            Song *song = playlists[playlistName].getSong(songName);
            if (song)
            {
                song->display();
            }
            else
            {
                std::cout << "Song not found in playlist.\n";
            }
        }
        else
        {
            std::cout << "Playlist not found.\n";
        }
    }

    void displayMainPlaylist() const
    {
        mainPlaylist.displaySongs();
    }

    void displayAllPlaylists() const
    {
        if (playlists.empty())
        {
            std::cout << "No playlists available.\n";
            return;
        }
        for (const auto &pair : playlists)
        {
            std::cout << "Playlist: " << pair.first << "\n";
            pair.second.displaySongs();
            std::cout << "\n";
        }
    }

    void deletePlaylist(const std::string &playlistName)
    {
        if (playlists.erase(playlistName))
        {
            std::cout << "Playlist deleted successfully!\n";
        }
        else
        {
            std::cout << "Playlist not found.\n";
        }
    }

    std::unordered_map<std::string, Playlist> &getAllPlaylists()
    {
        return playlists;
    }
};

int main()
{
    MP3Player player;
    unordered_map<string, Song> createdSongs;

    while (true)
    {
        cout << "\n--- MP3 Player Menu ---\n";
        cout << "1. Create Song\n";
        cout << "2. Display Song content\n";
        cout << "3. Delete Song\n";
        cout << "4. Create Playlist\n";
        cout << "5. Add Song to Playlist\n";
        cout << "6. Display All Playlists\n";
        cout << "7. Display All Created Songs\n";
        cout << "8. Delete Song from Playlist\n";
        cout << "9. Delete Playlist\n";
        cout << "10. Exit\n";
        cout << "Enter your choice: ";
        int choice;
        cin >> choice;
        cin.ignore();

        switch (choice)
        {
        case 1:
        {
            string name, copyright, singer, content;
            double length;

            cout << "Enter song name: ";
            getline(cin, name);
            cout << "Enter song length (in minutes): ";
            cin >> length;
            cin.ignore();
            cout << "Enter copyright info: ";
            getline(cin, copyright);
            cout << "Enter singer name: ";
            getline(cin, singer);
            cout << "Enter song content (lyrics): ";
            getline(cin, content);

            Song newSong(name, length, copyright, singer, content);
            createdSongs[name] = newSong;

            cout << "Song created successfully!\n";
            break;
        }
        case 2:
        {
            string songName;
            cout << "Enter the song name to display: ";
            getline(cin, songName);

            if (createdSongs.find(songName) != createdSongs.end())
            {
                createdSongs[songName].display();
            }
            else
            {
                cout << "Song not found!\n";
            }
            break;
        }
        case 3:
        {
            string songName;
            cout << "Enter the song name to delete: ";
            getline(cin, songName);

            if (createdSongs.erase(songName))
            {
                // ✅ Remove song from all playlists
                for (auto &playlistPair : player.getAllPlaylists())
                {
                    playlistPair.second.removeSong(songName);
                }

                cout << "Song deleted from system and all playlists successfully!\n";
            }
            else
            {
                cout << "Song not found!\n";
            }
            break;
        }
        case 4:
        {
            string playlistName;
            cout << "Enter playlist name: ";
            getline(cin, playlistName);
            player.createPlaylist(playlistName);
            cout << "Playlist created successfully!\n";
            break;
        }
        case 5:
        {
            string playlistName, songName;
            cout << "Enter playlist name: ";
            getline(cin, playlistName);
            cout << "Enter song name to add to playlist: ";
            getline(cin, songName);

            if (createdSongs.find(songName) != createdSongs.end())
            {
                player.addSongToPlaylist(playlistName, createdSongs[songName]);
                cout << "Song added to playlist successfully!\n";
            }
            else
            {
                cout << "Song not found!\n";
            }
            break;
        }
        case 6:
        {
            player.displayAllPlaylists();
            break;
        }
        case 7:
        {
            if (createdSongs.empty())
            {
                cout << "No songs created yet.\n";
            }
            else
            {
                for (const auto &pair : createdSongs)
                {
                    pair.second.display();
                }
            }
            break;
        }
        case 8:
        {
            string playlistName, songName;
            cout << "Enter playlist name: ";
            getline(cin, playlistName);
            cout << "Enter song name to delete from playlist: ";
            getline(cin, songName);

            player.removeSongFromPlaylist(playlistName, songName);
            break;
        }
        case 9:
        {
            string playlistName;
            cout << "Enter playlist name to delete: ";
            getline(cin, playlistName);

            player.deletePlaylist(playlistName);
            break;
        }
        case 10:
        {
            cout << "Exiting...\n";
            return 0;
        }
        default:
        {
            cout << "Invalid choice! Please try again.\n";
            break;
        }
        }
    }

    return 0;
}
