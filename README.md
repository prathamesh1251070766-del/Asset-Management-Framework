# Asset Management Framework

An offline, menu-driven C++ application for managing the lifecycle of physical and digital assets. Built as an Object-Oriented Programming course project for Turbo C++.

## Project domain

Asset Management / IT Asset Management

The application maintains an accountable, searchable register of organisational assets, including their assignment, status, maintenance, expiry, retirement, and audit history.

## Features

- Register physical assets: laptops, printers, projectors, and vehicles.
- Register digital assets: software licences, cloud subscriptions, and domain registrations.
- Search assets by name and view complete record details.
- Filter records by category, department, or lifecycle status.
- Assign and return physical assets with custodian, department, and expected-return information.
- Record and complete maintenance operations.
- Activate or deactivate digital assets; software activation respects the recorded licence quantity.
- Show alerts for overdue returns, expired assets, and due maintenance.
- Retire assets while retaining their records for traceability.
- Save validated asset data in `assets.txt` and operational history in `audit.txt`.
- Guard against duplicate asset IDs, duplicate physical serial numbers, invalid dates, malformed records, and unsafe file replacement.

## OOP design

The project uses an abstract `asset` base class for shared fields and behaviour. `physical_asset` and `digital_asset` provide intermediate categories, while concrete classes represent specific asset types.

```text
asset (abstract)
|- physical_asset
|  |- laptop
|  |- printer
|  |- projector
|  `- vehicle
`
   digital_asset
   |- software_licence
   |- cloud_subscription
   `- domain_registration
```

`asset_manager` owns the asset records, performs validation and lifecycle operations, manages text-file persistence, and produces reports.

Core OOP concepts demonstrated:

- Abstraction through pure virtual functions.
- Encapsulation through protected data and controlled member functions.
- Inheritance across physical, digital, and specific asset classes.
- Run-time polymorphism through `asset *` pointers and virtual methods.
- Constructors, a virtual destructor, dynamic memory management, and file handling.

## Source files

| File | Purpose |
| --- | --- |
| `ASSET.H` | Asset hierarchy declarations and shared constants. |
| `ASSET.CPP` | Asset class and derived-class implementations. |
| `ASSETMG.H` | Asset manager declaration. |
| `ASSETMG.CPP` | Storage, validation, lifecycle operations, alerts, reports, and audit handling. |
| `MAIN.CPP` | Menu-driven console user interface. |

## Build and run with Turbo C++

1. Open Turbo C++ 3.x in DOS or DOSBox.
2. Create or open a project containing `ASSET.CPP`, `ASSETMG.CPP`, and `MAIN.CPP`.
3. Keep `ASSET.H` and `ASSETMG.H` as header files only; do not compile them directly.
4. Use **Build All** or `F9` to build all three `.CPP` files together.
5. Run the generated executable from the project directory.

> `MAIN.CPP` alone cannot link successfully because the class method definitions are implemented in `ASSET.CPP` and `ASSETMG.CPP`.

## Data files

The application creates and uses these text files in the executable's working directory:

- `assets.txt` - persistent asset records.
- `audit.txt` - registration and lifecycle change history.
- Temporary and backup files may be created during safe save operations.

## Limitations and future scope

This is intentionally a lightweight, offline academic project. Possible future enhancements include user authentication, barcode support, database storage, role-based access, report sorting, asset utilisation analytics, depreciation calculations, and a graphical or web interface.

## License

This project is provided for academic and learning purposes.
