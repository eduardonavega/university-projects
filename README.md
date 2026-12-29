# University Projects

Smaller projects from my BSc in Informatics Engineering at the University of Coimbra, by **Eduardo Navega**. Code comments and program output are in Portuguese.

| Project | Description | Tech | Course |
|---|---|---|---|
| [`patient-manager`](patient-manager) | Console app that stores patients and their clinical records in linked lists, with file persistence and input validation. By Eduardo Navega and Tiago Silva | C | Procedural Programming, 2023/24 |
| [`poofs-invoicing`](poofs-invoicing) | Clients, products and invoices, with VAT rules by region and product type. By Eduardo Navega and Paulo Oliveira | Java | Object-Oriented Programming, 2024/25 |
| [`deichain`](deichain) | Blockchain simulation: miner threads compete through proof of work, validator processes check the blocks, and a statistics process reports the results | C, POSIX threads, System V IPC, OpenSSL | Operating Systems, 2024/25 |
| [`powerudp`](powerudp) | Reliable messaging over UDP: acknowledgements, retransmission, backoff and configuration by multicast | C, sockets, Docker | 2024/25 |
| [`guess-the-number`](guess-the-number) | Two Arduinos linked by serial: one picks a 5-bit number and the other sends the guesses, with three attempts per round. By Eduardo Navega and Tiago Silva | Arduino, C++ | Information Technology, 2023/24 |
| [`ardugotchi`](ardugotchi) | Virtual pet with buttons, LEDs and a light sensor. It gets hungry, bored and sleepy, and late care costs points. By Eduardo Navega and Tiago Silva | Arduino, C++ | Information Technology, 2023/24 |
| [`search-trees`](search-trees) | AVL, red-black tree and treap, compared with a plain binary tree on insertion time and rotations | Java | Algorithms and Data Structures, 2024/25 |
| [`jpeg-codec`](jpeg-codec) | JPEG-style pipeline: YCbCr conversion, chroma subsampling, 8x8 DCT, quantisation and DPCM, with the matching decoder | Python, NumPy, SciPy, OpenCV | 2024/25 |

## Run

```bash
cd patient-manager && gcc -Wall projeto.c lista_projeto.c -o gestor && ./gestor
```

```bash
cd poofs-invoicing && javac -encoding UTF-8 -d out Projeto/*.java && java -cp out Projeto.POOFSApp
```

```bash
cd deichain && make && ./Controller
```

In a second terminal, start one or more transaction generators with the reward (1 to 3) and the interval in milliseconds:

```bash
cd deichain && ./TxGen 1 200
```

Press `Ctrl+C` in the Controller to stop. `kill -USR1 <controller pid>` writes the ledger and the statistics to `DEIChain_log.txt` at any moment. `config.cfg` holds the number of miners, the pool size, the transactions per block and the ledger capacity.

```bash
cd powerudp && docker compose up --build
```

This starts the registration server, the multicast configuration server and two clients that exchange messages. The second client drops 30% of its packets to show the retransmissions.

```bash
cd search-trees && javac -encoding UTF-8 -d out *.java && java -cp out Main 5000 1000000 1
```

The arguments are the number of keys for the binary tree, the number for the other trees, and the repetitions. The binary tree is filled level by level and searches every node, so its time grows with the square of the keys.

```bash
cd jpeg-codec && pip install -r requirements.txt && python main.py photo.bmp
```

The codec shows each stage as a plot. Entropy coding is not implemented, so the final `.jpg` files are written by OpenCV.

Open the Arduino sketches in the Arduino IDE and upload them to an Uno:

- **guess-the-number**: LEDs on pins 8 to 12 of both boards. The primary has its button on pin 7. The secondary has the increment button on pin 7 and the guess button on pin 6. Connect TX to RX in both directions and join the grounds. Disconnect the serial wires while uploading.
- **ardugotchi**: LEDs on pins 11 (food), 12 (play) and 13 (sleep), buttons on pins 2, 3 and 4 in the same order. The light sensor goes from A0 to ground, with a 10 kΩ resistor from A0 to 5 V. Times run 10 times faster than in the assignment.

## Results and diagrams

### Search trees

Average insertion time of 1,000,000 keys and number of rotations, over 4 runs.

| Keys | AVL | Red-black | Treap |
|---|---:|---:|---:|
| Ascending, 5% repeated | 0.19 s, 949,980 | 0.21 s, 949,963 | 0.12 s, 949,985 |
| Descending, 5% repeated | 0.14 s, 949,980 | 0.18 s, 949,963 | 0.16 s, 949,985 |
| Random, 5% repeated | 0.81 s, 663,841 | 0.70 s, 554,369 | 0.86 s, 1,899,350 |
| Random, 90% repeated | 0.22 s, 69,724 | 0.20 s, 58,442 | 0.41 s, 200,826 |

### JPEG codec

Original image, quality 75 and quality 10:

![Original image and two quality levels](jpeg-codec/docs/quality.png)

### DEIChain

End of a short simulation with 5 miners:

```text
Miner 1: 0 valid, 3 invalid, 0 credits
Miner 2: 0 valid, 3 invalid, 0 credits
Miner 3: 1 valid, 2 invalid, 10 credits
Miner 4: 1 valid, 2 invalid, 10 credits
Miner 5: 1 valid, 2 invalid, 10 credits
Blocks checked: 15 (3 valid, 12 invalid)
Blocks in the ledger: 3
Transactions validated: 30
```

### POOFS invoicing

![Class diagram](poofs-invoicing/docs/class-diagram.png)

[Course report, in Portuguese](poofs-invoicing/docs/report.pt.pdf)

### Patient manager

[Course report, in Portuguese](patient-manager/docs/report.pt.pdf)

### Guess the number

![Circuit with two Arduino boards](guess-the-number/docs/circuit.png)

[Course report, in Portuguese](guess-the-number/docs/report.pt.pdf)

### Ardugotchi

![Ardugotchi circuit](ardugotchi/docs/circuit.png)

[Course report, in Portuguese](ardugotchi/docs/report.pt.pdf). The gaps listed there are fixed in this version.
