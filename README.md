# PUS-01 - Gniazda TCP i UDP (Linux)

Ten katalog zawiera proste programy kliencko-serwerowe w C, pokazujace roznice miedzy:

- UDP i TCP,
- IPv4 i IPv6,
- zwyklym socketem i socketem RAW.

Serwery odbieraja dane od klienta i sprawdzaja, czy przeslana liczba jest palindromem liczbowym (funkcja `is_palindrome()` z `libpalindrome.c`).

## Pliki i ich rola

- `libpalindrome.c`, `libpalindrome.h` - logika sprawdzania palindromu liczbowego.
- `server3.c` - serwer UDP IPv4.
- `client3.c` - klient UDP IPv4.
- `server3udp6.c` - serwer UDP IPv6.
- `client3udp6.c` - klient UDP IPv6.
- `server3tcp.c` - serwer TCP IPv4.
- `client3tcp.c` - klient TCP IPv4.
- `server3tcp6.c` - serwer TCP IPv6.
- `client3tcp6.c` - klient TCP IPv6.
- `clientraw.c` - klient wysylajacy recznie zbudowany pakiet UDP przez socket RAW (IPv4).
- `Makefile` - budowanie wszystkich programow.

## Jak to dziala

1. Klient laczy sie z serwerem (TCP) albo ustawia adres docelowy (UDP).
2. Uzytkownik wpisuje liczbe w terminalu klienta.
3. Serwer odbiera wiadomosc i wywoluje `is_palindrome(buffer, n)`.
4. Serwer odsylaja odpowiedz tekstowa:
   - `Palidrom`
   - `nie palindrom`
   - `niedozowolone znaki`
5. Pusty input w kliencie konczy sesje klienta (w wariancie UDP wysylany jest pusty datagram).

## Kompilacja

W katalogu `src`:

```bash
make
```

Polecenie buduje:

- `server3`, `client3`
- `server3udp6`, `client3udp6`
- `server3tcp`, `client3tcp`
- `server3tcp6`, `client3tcp6`
- `clientraw`

Czyszczenie:

```bash
make clean
```

## Przykladowe uruchomienia

Uzyj dwoch terminali: jeden na serwer, drugi na klienta.

### UDP IPv4

Terminal 1:

```bash
./server3 5000
```

Terminal 2:

```bash
./client3 127.0.0.1 5000
```

### UDP IPv6

Terminal 1:

```bash
./server3udp6 5001
```

Terminal 2:

```bash
./client3udp6 ::1 5001
```

### TCP IPv4

Terminal 1:

```bash
./server3tcp 5002
```

Terminal 2:

```bash
./client3tcp 127.0.0.1 5002
```

### TCP IPv6

Terminal 1:

```bash
./server3tcp6 5003
```

Terminal 2:

```bash
./client3tcp6 ::1 5003
```

### Klient RAW (IPv4)

```bash
sudo ./clientraw 127.0.0.1 5000
```

Uwaga: socket RAW zwykle wymaga uprawnien administratora (`sudo`).

## Wymagania

- Linux,
- kompilator `gcc`,
- `make`,
- dla `clientraw`: uprawnienia roota.

## Uwagi

- Programy nie maja rozbudowanej walidacji argumentow `argc` - uruchamiaj je z poprawna liczba parametrow.
- Odpowiedz serwera ma literowke (`Palidrom`) i jest zgodna z obecna implementacja.
