#pragma once
#include <Arduino.h>
#include <vector>

struct Departure {
    String station;
    String type;      // "UBAHN" or "SBAHN"
    String icon;       // "U" or "S"
    String line;
    String destination;
    long timeEpoch = 0;
    String timeStr;
    int delayMin = 0;
    bool cancelled = false;
};

struct DeparturesData {
    bool valid = false;
    std::vector<Departure> departures;
};

// Fetches and parses the departures API. No filtering is applied, all
// stations and lines are returned as-is, in the order provided by the API.
DeparturesData fetchDepartures();
