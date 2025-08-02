#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Structure to hold meeting details
struct Meeting
{
    int startTime;
    int endTime;

    // Constructor
    Meeting(int start, int end) : startTime(start), endTime(end) {}
};

// Class to manage meeting schedules
class MeetingScheduler
{
private:
    vector<Meeting> meetings;

    // Utility function to check if a new meeting overlaps with existing ones
    bool hasOverlap(int start, int end)
    {
        for (const auto &meeting : meetings)
        {
            if (max(meeting.startTime, start) < min(meeting.endTime, end))
            {
                return true; // Overlapping exists
            }
        }
        return false;
    }

public:
    // Add a new meeting
    bool addMeeting(int start, int end)
    {
        if (start >= end)
        {
            cout << "Invalid meeting time. Start time must be less than end time." << endl;
            return false;
        }

        if (!hasOverlap(start, end))
        {
            meetings.push_back(Meeting(start, end));
            sort(meetings.begin(), meetings.end(), [](Meeting a, Meeting b)
                 {
                     return a.startTime < b.startTime; // Sort by start time
                 });
            cout << "Meeting added successfully!" << endl;
            return true;
        }
        else
        {
            cout << "Meeting time overlaps with an existing meeting." << endl;
            return false;
        }
    }

    // Delete a meeting
    void deleteMeeting(int start)
    {
        for (auto it = meetings.begin(); it != meetings.end(); ++it)
        {
            if (it->startTime == start)
            {
                meetings.erase(it);
                cout << "Meeting deleted successfully!" << endl;
                return;
            }
        }
        cout << "Meeting not found!" << endl;
    }

    // View all meetings
    void viewMeetings()
    {
        if (meetings.empty())
        {
            cout << "No meetings scheduled." << endl;
        }
        else
        {
            cout << "Scheduled Meetings:" << endl;
            for (const auto &meeting : meetings)
            {
                cout << "Meeting from " << meeting.startTime << " to " << meeting.endTime << endl;
            }
        }
    }
};

// Main function
int main()
{
    MeetingScheduler scheduler;
    int choice, start, end;

    while (true)
    {
        cout << "\nMeeting Scheduler Menu:" << endl;
        cout << "1. Add a meeting (24Hr Format)" << endl;
        cout << "2. Delete a meeting" << endl;
        cout << "3. View all meetings" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter start time: ";
            cin >> start;
            cout << "Enter end time: ";
            cin >> end;
            scheduler.addMeeting(start, end);
            break;

        case 2:
            cout << "Enter the start time of the meeting to delete: ";
            cin >> start;
            scheduler.deleteMeeting(start);
            break;

        case 3:
            scheduler.viewMeetings();
            break;

        case 4:
            cout << "Exiting..." << endl;
            return 0;

        default:
            cout << "Invalid choice. Try again." << endl;
        }
    }

    return 0;
}
