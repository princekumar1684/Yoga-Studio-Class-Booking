
#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>
using namespace std;

// Seat Class
class Seatss
{
public:
    char row;
    int number;
    bool booked;

    Seat()
    {
        row = 'A';
        number = 0;
        booked = false;
    }

    void display()
    {
        if (booked)
            cout << "[ X ] ";
        else
            cout << "[ " << row << number << " ] ";
    }
};

// Screen Class
class Screen
{
public:
    Seat seats[10];

    Screen()
    {
        for (int i = 0; i < 10; i++)
        {
            if (i < 5)
                seats[i].row = 'A';
            else
                seats[i].row = 'B';

            seats[i].number = (i % 5) + 1;
            seats[i].booked = false;
        }
    }

    void displaySeats()
    {
        cout << "\n       SCREEN\n\n";

        for (int i = 0; i < 10; i++)
        {
            seats[i].display();

            if ((i + 1) % 5 == 0)
                cout << endl;
        }
    }

    int findSeat(char r, int n)
    {
        if ((r != 'A' && r != 'B') || n < 1 || n > 5)
            throw out_of_range("Invalid row or seat number!");

        int index;

        if (r == 'A')
            index = n - 1;
        else
            index = n + 4;

        return index;
    }

    void bookSeat(char r, int n)
    {
        int index = findSeat(r, n);

        if (seats[index].booked)
            throw runtime_error("Seat is already booked!");

        seats[index].booked = true;
    }

    void cancelSeat(char r, int n)
    {
        int index = findSeat(r, n);

        if (!seats[index].booked)
            throw runtime_error("Seat is not booked!");

        seats[index].booked = false;
    }

    void loadSeat(char r, int n, bool status)
    {
        int index = findSeat(r, n);
        seats[index].booked = status;
    }

    void occupancy()
    {
        int count = 0;

        for (int i = 0; i < 10; i++)
        {
            if (seats[i].booked)
                count++;
        }

        cout << "\nBooked Seats: " << count;
        cout << "\nAvailable Seats: " << 10 - count;
        cout << "\nOccupancy: " << count * 10 << "%\n";
    }
};

// Show Class
class Show
{
public:
    string movieName;
    string time;
    Screen screen;

    Show(string name, string t)
    {
        movieName = name;
        time = t;
    }

    void displayShow()
    {
        cout << "\nMovie: " << movieName;
        cout << "\nTime: " << time << endl;
    }
};

// Save all seat status in file
void saveSeats(Show shows[], int total)
{
    ofstream file("seats.txt");

    for (int i = 0; i < total; i++)
    {
        for (int j = 0; j < 10; j++)
        {
            file << i << " "
                 << shows[i].screen.seats[j].row << " "
                 << shows[i].screen.seats[j].number << " "
                 << shows[i].screen.seats[j].booked << endl;
        }
    }

    file.close();
}

// Load seat status from file
void loadSeats(Show shows[], int total)
{
    ifstream file("seats.txt");

    if (!file)
        return;

    int movieIndex, number, status;
    char row;

    while (file >> movieIndex >> row >> number >> status)
    {
        if (movieIndex >= 0 && movieIndex < total)
        {
            try
            {
                shows[movieIndex].screen.loadSeat(
                    row, number, status
                );
            }
            catch (exception &e)
            {
                cout << e.what() << endl;
            }
        }
    }

    file.close();
}

// Booking Class
class Booking
{
public:
    static int bookingCounter;

    void book(Show &s, int index, Show shows[], int total)
    {
        char row;
        int number;

        s.screen.displaySeats();

        cout << "\nEnter row (A/B): ";
        cin >> row;

        if (row >= 'a' && row <= 'z')
            row = row - 32;

        cout << "Enter seat number (1-5): ";
        cin >> number;

        try
        {
            s.screen.bookSeat(row, number);

            bookingCounter++;

            ofstream file("bookings.txt", ios::app);

            file << "Booking ID: " << bookingCounter
                 << " | Movie: " << s.movieName
                 << " | Row: " << row
                 << " | Seat: " << number << endl;

            file.close();

            ofstream counterFile("counter.txt");
            counterFile << bookingCounter;
            counterFile.close();

            saveSeats(shows, total);

            cout << "\nBooking Successful!";
            cout << "\nBooking ID: " << bookingCounter << endl;
        }
        catch (exception &e)
        {
            cout << "\nError: " << e.what() << endl;
        }
    }

    void cancel(Show &s, Show shows[], int total)
    {
        char row;
        int number;

        cout << "\nEnter row (A/B): ";
        cin >> row;

        if (row >= 'a' && row <= 'z')
            row = row - 32;

        cout << "Enter seat number (1-5): ";
        cin >> number;

        try
        {
            s.screen.cancelSeat(row, number);

            ofstream file("bookings.txt", ios::app);

            file << "Cancellation | Movie: " << s.movieName
                 << " | Row: " << row
                 << " | Seat: " << number << endl;

            file.close();

            saveSeats(shows, total);

            cout << "\nSeat Cancelled Successfully!\n";
        }
        catch (exception &e)
        {
            cout << "\nError: " << e.what() << endl;
        }
    }

    void viewHistory()
    {
        ifstream file("bookings.txt");

        if (!file)
        {
            cout << "\nNo booking history found!\n";
            return;
        }

        string line;

        cout << "\n===== BOOKING HISTORY =====\n";

        while (getline(file, line))
            cout << line << endl;

        file.close();
    }
};

int Booking::bookingCounter = 0;

// Main Function
int main()
{
    Show shows[3] = {
        Show("Avengers", "10:00 AM"),
        Show("Avatar 2", "2:00 PM"),
        Show("Spider-Man", "6:00 PM")
    };

    // Load previous seat records
    loadSeats(shows, 3);

    // Load previous booking ID
    ifstream counterFile("counter.txt");

    if (counterFile)
        counterFile >> Booking::bookingCounter;

    counterFile.close();

    Booking b;
    int choice, movie;

    do
    {
        cout << "\n\n===== MOVIE THEATRE MANAGEMENT =====";
        cout << "\n1. Display Movies";
        cout << "\n2. Display Seat Layout";
        cout << "\n3. Book Seat";
        cout << "\n4. Cancel Seat";
        cout << "\n5. Occupancy Report";
        cout << "\n6. Booking History";
        cout << "\n7. Exit";

        cout << "\nEnter choice: ";
        cin >> choice;

        if (choice >= 2 && choice <= 5)
        {
            cout << "\nSelect Movie:\n";

            for (int i = 0; i < 3; i++)
            {
                cout << i + 1 << ". "
                     << shows[i].movieName << endl;
            }

            cout << "Enter movie number: ";
            cin >> movie;

            if (movie < 1 || movie > 3)
            {
                cout << "\nInvalid Movie Selection!";
                continue;
            }

            int index = movie - 1;

            switch (choice)
            {
            case 2:
                shows[index].displayShow();
                shows[index].screen.displaySeats();
                break;

            case 3:
                b.book(shows[index], index, shows, 3);
                break;

            case 4:
                b.cancel(shows[index], shows, 3);
                break;

            case 5:
                shows[index].displayShow();
                shows[index].screen.occupancy();
                break;
            }
        }
        else
        {
            switch (choice)
            {
            case 1:
                cout << "\n===== AVAILABLE MOVIES =====\n";

                for (int i = 0; i < 3; i++)
                    shows[i].displayShow();

                break;

            case 6:
                b.viewHistory();
                break;

            case 7:
                cout << "\nThank You!";
                break;

            default:
                cout << "\nInvalid Choice!";
            }
        }

    } while (choice != 7);

    return 0;
}