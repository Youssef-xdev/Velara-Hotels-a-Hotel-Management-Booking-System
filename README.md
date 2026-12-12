<p align="center">
  <img src="assets/velara-logo.png" alt="Velara Hotels logo" width="760">
</p>

<h1 align="center">Velara Hotels</h1>

<p align="center">
  <strong>Hotel Management & Booking System</strong><br>
  A C++ application paired with a luxury hotel website.
</p>

---

## Overview

Velara Hotels is a hotel management project built around two parts: a C++ console application and a separate browser-based website. Together, they demonstrate common hotel operations, including room management, reservations, guest services, and manager functions.

## Features

### C++ Console Application
- View and search rooms by type or price.
- Create and cancel reservations.
- Manage guest check-in and check-out.
- Track room availability and housekeeping.
- Place room-service orders and calculate bills.
- Manager tools for room prices, revenue reports, guest history, and backups.

### Website
- Luxury hotel landing page with rooms, dining, experiences, and contact sections.
- Browse rooms and search availability.
- Create and manage reservations.
- Manager dashboard for rooms, guests, reservations, and housekeeping.
- Room-service ordering and billing.
- Revenue reports and guest history.

## Technologies

| Technology | Purpose |
|---|---|
| C++ | Console-based hotel management system |
| HTML5 | Website structure |
| CSS3 | Styling and responsive layout |
| JavaScript | Website functionality |
| localStorage | Stores demo website data in the browser |

## Project Structure

```text
Velara-Hotels/
├── README.md
├── assets/
│   └── velara-logo.png
├── main.cpp
├── UI.cpp / UI.hpp
├── Room.cpp / Room.hpp
├── Guest.cpp / Guest.hpp
├── Reservation.cpp / Reservation.hpp
├── CheckInManager.cpp / CheckInManager.hpp
├── CheckOutManger.cpp
├── Manager.cpp / Manager.hpp
├── RoomSearch.cpp / RoomSearch.hpp
├── HousekeepingTracker.cpp
├── MenuManage.cpp / MenuManage.hpp
├── GuestHistory.cpp / GuestHistory.hpp
├── RevenueReporter.cpp / RevenueReporter.hpp
├── SystemBackup.cpp
└── ui/
    ├── index.html
    └── img/
```

## Getting Started

### Run the C++ Application

Make sure a C++ compiler such as **g++** is installed.

```bash
g++ -std=c++17 *.cpp -o hotel_system
```

Run the compiled application:

**Windows (PowerShell)**
```powershell
.\hotel_system.exe
```

**Linux / macOS**
```bash
./hotel_system
```

### Open the Website

Open `ui/index.html` in a modern web browser. No build step is required.

## Manager Demo Login

```text
Password: admin123
```