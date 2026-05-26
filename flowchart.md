# Flowchart: Flight Reservation Management System

Below is the flowchart representing the algorithm of the Flight Reservation Management System using Mermaid.js syntax.

```mermaid
flowchart TD
    Start([Start]) --> Init[/Initialize Flights Array/]
    Init --> Display[/Display Available Flights/]
    Display --> InputName[/Input Passenger Name/]
    InputName --> InputFlightNo[/Input Flight Number/]
    InputFlightNo --> InputType[/Input Ticket Type E/B/]
    InputType --> InputTrip[/Input Trip Type 1-One way / 2-Return/]
    
    InputTrip --> CheckType{Type == B?}
    CheckType -- Yes --> InputSeat[/Input Seat Number/]
    InputSeat --> InputCat
    CheckType -- No --> SetFreeSeat[Set Seat = 'Free Seating']
    SetFreeSeat --> InputCat[/Input Category I/A/S/D/]
    
    InputCat --> FindFlight[Search Flight Array for Flight No]
    FindFlight --> ValidFlight{Found Valid Flight?}
    ValidFlight -- No --> Error[/Display 'Invalid Flight Number'/]
    Error --> End([End])
    
    ValidFlight -- Yes --> CheckType2{Type == E?}
    CheckType2 -- Yes --> AddEconomy[Price += Economy Price]
    CheckType2 -- No --> AddBusiness[Price += Business Price]
    
    AddEconomy --> CheckReturn{Trip == 2?}
    AddBusiness --> CheckReturn
    
    CheckReturn -- Yes --> GetReturnFlight[Find Return Flight Index]
    GetReturnFlight --> CheckReturnClass{Type == E?}
    CheckReturnClass -- Yes --> AddReturnEconomy[Price += Return Economy Price]
    CheckReturnClass -- No --> AddReturnBusiness[Price += Return Business Price]
    
    AddReturnEconomy --> CalcDiscount
    AddReturnBusiness --> CalcDiscount
    
    CheckReturn -- No --> CalcDiscount[Calculate Discount Rate based on Category]
    
    CalcDiscount --> ComputeDiscount[Discount = Price * Discount Rate]
    ComputeDiscount --> ComputeNet[Net Price = Price - Discount]
    
    ComputeNet --> PrintOutput[/Print Customer Information and Receipt/]
    
    PrintOutput --> CheckDisable{Category == D?}
    CheckDisable -- Yes --> PrintNote[/Print Note: Wheelchair provided/]
    PrintNote --> End
    CheckDisable -- No --> End
```
