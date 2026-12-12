# TechParts Kenya — Invoice Generator (C)

A command-line invoice generator written in C. It collects customer details and
up to 10 line items, applies a tiered discount and 16% VAT, then prints a
formatted tax invoice.

Built for **CAT 2 — C Programming for Engineers**, Dedan Kimathi University of Technology.

**Authors:** _Your Name_ and _Partner's Name_

## See it run (no install needed)

Open the **Actions** tab of this repository, click the latest *Build and run invoice demo*
run, then open the **Run with sample input** step to see the program's output.

## Run it yourself

```bash
gcc -Wall -o invoice invoice.c
./invoice                      # interactive
./invoice < sample_input.txt   # with the bundled sample data
```

On Windows with MinGW use `invoice.exe`.

## Sample output

```
============================================================
                    TAX INVOICE
============================================================
BILL TO:
  Name    : John Mwangi
  Phone   : +254 701 234 567
  Address : P.O Box 1234, Nyeri
  Email   : jmwangi@email.com
------------------------------------------------------------
No.  Description              Qty    Unit(KES)   Total(KES)
------------------------------------------------------------
1    Arduino Uno Board          5      2500.00     12500.00
2    Servo Motor SG90          10       850.00      8500.00
3    Ultrasonic Sensor          8       650.00      5200.00
------------------------------------------------------------
SUBTOTAL (KES):                                    26200.00
DISCOUNT RATE:                                           5%
DISCOUNT AMOUNT (KES):                              1310.00
AMOUNT AFTER DISCOUNT (KES):                       24890.00
VAT @ 16% (KES):                                    3982.40
------------------------------------------------------------
GRAND TOTAL (KES):                                 28872.40
============================================================
```

## Discount rules

| Subtotal (KES) | Discount |
|---|---|
| 100,000 and above | 15% |
| 50,000 – 99,999 | 10% |
| 20,000 – 49,999 | 5% |
| Below 20,000 | none |

## C concepts demonstrated

`printf`/`scanf` · variables and data types · arithmetic, relational and logical
operators · `if`, `if-else`, `else-if` ladder · `for` loops · arrays ·
structures (`Customer`, `Item`) · user-defined functions · pointers for
pass-by-reference.
