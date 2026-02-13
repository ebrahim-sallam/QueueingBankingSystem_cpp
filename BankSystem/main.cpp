#include <iostream>
#include <queue>
#include <vector>
#include <random>
using namespace std;

double generateExponentialTime(double mean)
{
    static random_device rd;
    static default_random_engine generator(rd());
    exponential_distribution<double> distribution(1.0 / mean);
    return distribution(generator);
}

struct Teller
{
    bool busy = false;
    double freeTime = 0.0;
    int customersServiced = 0;
};

int main()
{
    const double MEAN_ARRIVAL_TIME = 5.0;
    const double SERVICE_TIME = 10.0;
    const double SIMULATION_LENGTH = 360.0;   //6h

    int numberOfTellers;
    cout << "Enter number of Tellers: ";
    cin >> numberOfTellers;

    vector<Teller> tellers(numberOfTellers);
    queue<double> waitingCustomers;
    double currentTime = 0.0;
    double nextArrivalTime = generateExponentialTime(MEAN_ARRIVAL_TIME);
    int customersArrived = 0;
    double totalWaitTime = 0.0;
    bool acceptingCustomers = true;

    cout << "__________Simulation_Started__________\n";
    while(currentTime < SIMULATION_LENGTH || !waitingCustomers.empty())
    {
        double nextEventTime;

        if (acceptingCustomers)
            nextEventTime = nextArrivalTime;
        else
            nextEventTime = -1;

        for (int i = 0; i < numberOfTellers; i++)
        {
            if (tellers[i].busy)
            {
                if (nextEventTime == -1 || tellers[i].freeTime < nextEventTime)
                {
                    nextEventTime = tellers[i].freeTime;
                }
            }
        }

        currentTime = nextEventTime;

        if (currentTime > SIMULATION_LENGTH)
        {
            acceptingCustomers = false;
        }

        if (acceptingCustomers && currentTime == nextArrivalTime)
        {
            customersArrived++;
            cout << "Time " << currentTime << " : Customer #" << customersArrived << " arrived\n";

            bool assigned = false;

            for (int i = 0; i < numberOfTellers; i++)
            {
                if (!tellers[i].busy && currentTime + SERVICE_TIME <= SIMULATION_LENGTH)
                {
                    tellers[i].busy = true;
                    tellers[i].freeTime = currentTime + SERVICE_TIME;
                    tellers[i].customersServiced++;
                    assigned = true;
                    cout << " --> Started service with Teller #" << i+1 << "\n";
                    break;
                }
            }

            if (!assigned)
            {
                waitingCustomers.push(currentTime);
                cout << " --> Joined the queue (queue size: " << waitingCustomers.size() << ")\n";
            }

            nextArrivalTime = currentTime + generateExponentialTime(MEAN_ARRIVAL_TIME);
            // if(nextArrivalTime > SIMULATION_LENGTH)
            //     break;
        }

        for (int i = 0; i < numberOfTellers; i++)
        {
            if (tellers[i].busy && tellers[i].freeTime == currentTime)
            {
                tellers[i].busy = false;
                cout << "Time " << currentTime << " : Teller #" << i+1 << " finished service\n";

                if (!waitingCustomers.empty())
                {
                    double arrivalTime = waitingCustomers.front();
                    waitingCustomers.pop();

                    double waitTime = currentTime - arrivalTime;
                    totalWaitTime += waitTime;

                    tellers[i].busy = true;
                    tellers[i].freeTime = currentTime + SERVICE_TIME;
                    tellers[i].customersServiced++;
                    cout << " --> Customer from queue started service (waited " << waitTime << " minutes)\n";

                }
            }
        }

        bool allTellersFree = true;
        for (int i = 0; i < numberOfTellers; i++)
        {
            if (tellers[i].busy)
            {
                allTellersFree = false;
                break;
            }
        }

        if (!acceptingCustomers && waitingCustomers.empty() && allTellersFree)
            break;
    }



    cout << "\n----------------------------------------\n";
    cout << "          Simulation Result";
    cout << "\n----------------------------------------\n";
    cout << "Customers Arrived: " << customersArrived << "\n";
    cout << "Customers Serviced: ";
    int totalServiced = 0;

    for (int i = 0; i < numberOfTellers; i++)
    {
        totalServiced += tellers[i].customersServiced;
        cout << "\n  - Teller #" << i+1 << ": " << tellers[i].customersServiced << " Customers";
    }

    cout << "\nAverage Waiting Time: ";

    if (totalServiced > 0)
        cout << totalWaitTime / totalServiced << " minutes\n";
    else
        cout << "N/A\n";

    cout << "----------------------------------------\n";

    return 0;
}