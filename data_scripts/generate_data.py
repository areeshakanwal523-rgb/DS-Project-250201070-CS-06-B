import random, csv, sys

N = int(sys.argv[1]) if len(sys.argv) > 1 else 100000
random.seed(42)

first = ["Ali", "Ahmed", "Sara", "Hina", "Usman", "Ayesha", "Bilal", "Fatima", "Hamza", "Zainab", "Areesha", "Hira"]
last = ["Khan", "Malik", "Shah", "Raza", "Butt", "Iqbal", "Sheikh", "Qureshi"]
airports = ["ISB", "LHE", "KHI", "DXB", "DOH", "JED", "LHR", "JFK", "IST", "PEW"]

ids = list(range(1, N + 1))
random.shuffle(ids)  # random order so list/AVL do not get sorted input

with open("data/baggage_100k.csv", "w", newline="") as f:
    w = csv.writer(f)
    for i in ids:
        o, d = random.sample(airports, 2)
        w.writerow([f"BG{i:06d}",
                    f"{random.choice(first)} {random.choice(last)}",
                    f"PK{random.randint(100, 999)}",
                    o, d,
                    random.randint(5, 40),
                    random.randint(0, 4)])
print("Generated", N, "records")
