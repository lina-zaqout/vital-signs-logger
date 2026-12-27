# Vital Signs Logger

A small C++ console program that records patient **vital signs** and flags values that are **outside the normal adult range**.

> For educational use only, not medical advice.

## Features

- Add readings with patient name, sex, date of birth and chief complaint
- Automatically generate a random patient ID when a new patient is added
- Reuse the same patient ID for additional readings with the same full name and date of birth
- Age is calculated from the date of birth
- Records heart rate, respiratory rate, blood pressure, temperature and SpO2
- Input is validated, so impossible values are asked for again
- View all readings or search by patient ID
- Modify or delete a reading
- Export all readings to `medical_report.txt`

## Build and Run

Requires a C++11 compiler (e.g. g++).

```bash
g++ -std=c++11 -o Main Main.cpp
./Main
```

On Windows: `Main.exe`.

## How It Works

1. Choose an option from the menu.
2. To add a reading, enter:
   - Patient name
   - Sex: `M` or `F`
   - Date of birth as `DD/MM/YYYY`
   - Chief complaint
   - Heart rate, respiratory rate, blood pressure, temperature and SpO2
3. When a new patient is added, the program automatically generates a random patient ID (e.g. `PT-12345`). The ID is displayed after the reading is saved.
4. When adding another reading for a patient with the same full name and date of birth, the program reuses that patient's existing ID.
5. Choose **View all readings** or **View by patient ID** to see readings and their status. To search for a patient's readings, enter their patient ID.

## Example Run

```
=== Vital Signs Logger ===
1. Add reading
2. View all readings
3. View by patient ID
4. Modify a reading
5. Delete a reading
6. Export report to file
7. Exit
Choose: 1
Patient name: Sara Ali
Sex (M/F): f
Date of birth (DD/MM/YYYY): 14/03/1990
Chief complaint: Headache
Heart rate (bpm): 108
Respiratory rate (breaths/min): 18
Systolic BP: 145
Diastolic BP: 92
Temperature (Celsius): 37.2
Oxygen SpO2 (%): 97
Reading saved!
Patient ID: PT-12345

=== Vital Signs Logger ===
1. Add reading
2. View all readings
3. View by patient ID
4. Modify a reading
5. Delete a reading
6. Export report to file
7. Exit
Choose: 2
Patient ID: PT-12345
Sara Ali | Female, 36 years old (born 14/03/1990)
 Chief complaint: Headache
 Reading on 26/12/2026 at 17:52 | HR 108 | RR 18 | BP 145/92 | Temp 37.2 C | SpO2 97%
 Status: [High heart rate (tachycardia)] [High blood pressure]
```

## Input Limits

| Value | Accepted |
|-------|----------|
| Heart rate | 20 to 250 bpm |
| Respiratory rate | 4 to 80 breaths/min |
| Systolic BP | 40 to 260 mmHg, higher than diastolic |
| Diastolic BP | 20 to 150 mmHg |
| Temperature | 30.0 to 45.0 °C |
| SpO2 | 50 to 100% |

## Warning Ranges

| Vital sign | Flagged when |
|------------|--------------|
| Heart rate | Below 60 or above 100 bpm |
| Respiratory rate | Below 10 or above 20 breaths/min |
| High blood pressure | 140/90 or higher (either number) |
| Very high blood pressure | 180/120 or higher (either number) |
| Low blood pressure | Systolic 90 or lower |
| Temperature | Below 36 or above 38 °C |
| Oxygen SpO2 | 92% or lower, below 90% is an emergency |

The ranges are for adults.

- One high blood pressure reading is not a diagnosis. WHO requires high readings on two different days.
- The 92% oxygen limit follows the WHO reference card. The pulse oximetry manual, written for anaesthesia care, treats 94% or lower as low.

**References:**

- [WHO Emergency Unit Form reference card](https://cdn.who.int/media/docs/default-source/documents/emergency-care/reference-card-for-who-emergency-unit-form-general.pdf?sfvrsn=27cef0a_2)
- [WHO hypertension fact sheet](https://www.who.int/news-room/fact-sheets/detail/hypertension)
- [WHO Pulse Oximetry Training Manual](https://cdn.who.int/media/docs/default-source/patient-safety/pulse-oximetry/who-ps-pulse-oxymetry-training-manual-en.pdf)

## Customizing

The heart rate, respiratory rate and oxygen limits are constants at the top of `Main.cpp`, for example `HR_MIN`, `HR_MAX`, `RR_MIN`, `RR_MAX` and `SPO2_CRITICAL`. Blood pressure and temperature limits are in `checkReading`. Change them and recompile.

## Limitations

- Patient readings and their IDs are kept in memory only while the program is running. Exported reports include the IDs, but the program does not reload them when restarted.
- Patients with the same full name and date of birth are treated as the same patient and share an ID.
- The program is designed for adult vital-sign reference ranges.
- Children can be entered, but their warnings are not reliable because only adult ranges are used.

**Disclaimer:** Vital Signs Logger is an educational programming project. It is not a medical device and MUST NOT be used to diagnose, monitor, or make treatment decisions about actual patients.

## License

Released under the [MIT License](LICENSE).
