📁 Project Overview
This project is composed of multiple C++ modules, each implementing a distinct system with class-based architecture and command-line interfaces.

📂 Modules
1. file_system.cpp – 📄 File Management System
Supports full CRUD operations (Create, Read, Update, Delete) on files.

Maintains a version history for each file.

Allows reverting to previous versions of a file easily.

Ideal for simulating basic version control at the file level.

2. directory.cpp – 📁 Directory Management System
Supports CRUD operations on directories.

Can create, list, rename, and delete directories.

Useful for building and navigating a simulated file system structure.

3. MusicPlayer.cpp – 🎵 MP3 Player & Playlist Manager
Object-oriented design for managing songs and playlists.

Features:

Create and delete songs.

Add song lyrics/content.

Display all created songs.

Create and delete playlists.

Add songs to playlists or remove them individually.

Display all playlists with their songs.

Automatically removes a song from all playlists when it is deleted from the system.

Keeps original song data even if removed from a specific playlist.

4. meeting.cpp – 🗓️ Meeting Scheduler
Class-based meeting management system.

Features:

Create and schedule meetings.

Detect and display overlapping meetings.

Delete a specific meeting.

Helps avoid double-booking by identifying conflicts in scheduling.

🛠 How to Compile & Run
Make sure you have a C++ compiler installed (like g++), then use:

g++ file_system.cpp -o file_system
./file_system

g++ directory.cpp -o directory
./directory

g++ MusicPlayer.cpp -o music_player
./music_player

g++ meeting.cpp -o meeting
./meeting

✅ Notes
All modules are independent and can be compiled and executed separately.

Each file represents a self-contained CLI application for practicing OOP and system simulation concepts.
