# Test 802.1Qci PSFP and stream forwarding with two AM62P boards

This guide tests the example functions in `EX_ses_example_app.c` with two AM62P Linux boards and an ADINx310 switch.

## Test topology

Assumptions for this procedure:

- **AM62P-1** runs the DP TSN application and controls the ADINx310 over SPI. Its Ethernet interface sends test traffic into switch port 2.
- **AM62P-2** receives traffic forwarded out of switch port 3.
- The ADINx310's physical port labels match the port numbers used in the example. Confirm this against your board wiring and switch configuration.
- Both AM62P boards run Linux and have Ethernet interfaces available. The AM62P SK EVM has two external Ethernet ports; interface names depend on the image and device-tree setup.

```mermaid
flowchart LR
    A[AM62P-1<br/>DP app + traffic sender] -->|eth0: VLAN 1, PCP 4| I
    A -. SPI control .-> SW
    subgraph SW[ADINx310 switch]
        I[Ingress port 2] --> F[PSFP filter<br/>+ stream lookup]
        F --> O[Egress port 3]
    end
    O --> B[AM62P-2<br/>packet capture on eth0]
```

If AM62P-1 cannot reach the switch over SPI in your hardware design, use the board that has the SPI connection to run the DP application. The packet sender can be a different Ethernet-attached host, as long as it is connected to switch port 2.

## What the code configures

The sample configuration uses:

| Item | Sample value |
|---|---:|
| Switch ingress port | 2 |
| Destination MAC | `00:00:00:00:22:22` |
| VLAN ID | 1 |
| PCP | 4 |
| Maximum SDU | 850 bytes |
| Egress port map | `0x08` (switch port 3 in the vendor example) |
| Stream gate / flow meter | Not attached (`0xFF`) |
| Oversize blocking | Disabled |

Call `EX_Configure_8021Qci_PSFP_StreamFilter()` first. It allocates and programs the PSFP stream filter. Then call `EX_Configure_8021Qcc_Stream()`. It adds a stream lookup entry matching the destination MAC and VLAN, links the entry to the PSFP filter, and sets the egress port map.

**Protocol scope:** this exercises the switch data path configured through the SES API. It does not implement a full 802.1Qcc centralized configuration system such as a CNC/CUC, nor does it exchange a reservation protocol between the AM62P boards. PSFP is configured as a stream filter here; a stream gate and flow meter are not configured. Also, because oversize blocking is disabled in the sample, the 850-byte value alone does not make oversized frames drop.

## 1. Prepare the boards and cables

1. Connect AM62P-1 Ethernet to ADINx310 switch port 2.
2. Connect ADINx310 switch port 3 to AM62P-2 Ethernet.
3. Connect AM62P-1's configured SPI bus to the switch management interface as required by your hardware design.
4. Boot both boards and log in on their serial consoles or SSH sessions.
5. On each AM62P, identify the actual Ethernet interface name and check carrier:

   ```sh
   ip -br link
   ip -br address
   ethtool eth0
   ```

   Replace `eth0` below with the interface connected to the ADINx310. Check that `Link detected: yes` is reported. The board images may name interfaces differently.

6. On AM62P-1, check that the SPI device exists and that the application user can open it:

   ```sh
   ls -l /dev/spidev*
   ```

   The `config.json` used by the application must identify the correct SPI device, GPIO, speed, and switch port initialization for your hardware. The project example loads `config.json` from its current working directory.

## 2. Build and run the DP application

From the project build environment, build the library:

```sh
make DEBUG=1
```

The repository Makefile builds `bin/libtsn.so`; it does not build `EX_ses_example_app.c`. Build the application using your application project's normal target and link it to this library. Run the application from the directory containing its valid `config.json`.

The two example functions are not called automatically by `main()`. Call them after `DP_TSN_Init()` succeeds and before the menu loop, or add them as menu actions:

```c
if (EX_Configure_8021Qci_PSFP_StreamFilter() != DP_SUCCESS) {
    printf("PSFP setup failed\n");
    return EXIT_FAILURE;
}

if (EX_Configure_8021Qcc_Stream() != DP_SUCCESS) {
    printf("Stream setup failed\n");
    return EXIT_FAILURE;
}
```

Run the setup once per switch reset. Repeated setup attempts can allocate additional stream-filter and stream-table entries.

The output below shows a successful setup. The switch allocates the indexes at runtime.

```text
Configured 802.1Qci PSFP stream filter 5 on ingress port 2.

--- PSFP Stream Filter Status ---
  Port                     : 2
  Filter index             : 5
  Stream handle            : 5
  Priority                 : 4
  Maximum SDU              : 850 bytes
  Oversize blocking        : Disabled
  Stream gate reference    : None
  Flow meter reference     : None
  Valid                    : Yes
  Blocked                  : No

Added stream lookup entry 12 for VLAN 1, egress map 0x08.

--- 802.1Qcc Stream Lookup Status ---
  Stream lookup index      : 12
  Egress port map          : 0x08
  Cut-through forwarding   : Disabled
  Receive filter index     : 5
  Transmit filter index    : None
  Sequence operation index : None
```

Treat a nonzero return code or `Valid: No` as a setup or readback failure.

### What each status field means

The two status blocks describe different tables: the first is the ingress PSFP stream-filter entry; the second is the stream lookup entry that refers to that filter and selects where matching traffic can egress.

#### PSFP stream-filter status

| Printed field | Meaning for this example |
|---|---|
| `Port: 2` | The DP/SES port index where the PSFP filter is configured (the ingress port in this test). Confirm how this index maps to the physical connector on your board. |
| `Filter index: 5` | The allocated stream-filter table entry number. Other runs may allocate a different index. |
| `Stream handle: 5` | The stream handle configured in this filter. The sample deliberately uses the filter index as the handle. |
| `Priority: 4` | The filter's configured priority specification. This value alone does not confirm that transmitted packets have VLAN PCP 4; the test guide sets PCP on the sender separately. |
| `Maximum SDU: 850 bytes` | The configured maximum SDU size for the filter. |
| `Oversize blocking: Disabled` | The option that blocks frames exceeding the maximum SDU is disabled. Therefore, this setting alone does not make packets larger than 850 bytes drop. |
| `Stream gate reference: None` | `0xFF` (`255`) is the sample's sentinel for no stream gate association. |
| `Flow meter reference: None` | `0xFF` (`255`) is the sample's sentinel for no flow meter association. |
| `Valid: Yes` | The switch reports the filter table entry as valid. |
| `Blocked: No` | The switch does not report the stream filter as blocked. It does not prove traffic is flowing or that every other forwarding condition is satisfied. |

#### 802.1Qcc stream-lookup status

| Printed field | Meaning for this example |
|---|---|
| `Stream lookup index: 12` | The table index returned when the stream entry was added. This is distinct from PSFP filter index 5 and may vary between runs. |
| `Egress port map: 0x08` | A bit mask selecting port index 3: `0x08` is binary `00001000`, with bit 3 set. Confirm the DP/SES port-index-to-connector mapping on your board. |
| `Cut-through forwarding: Disabled` | Cut-through forwarding is not enabled for this stream entry. |
| `Receive filter index: 5` | The stream lookup entry refers to PSFP filter index 5, linking the two table entries. |
| `Transmit filter index: None` | No transmit-side stream filter is associated with this lookup entry. |
| `Sequence operation index: None` | No FRER sequence-generation or sequence-recovery operation is associated with this entry. |

`Added stream lookup entry 12 for VLAN 1` means the stream entry was installed for VLAN ID 1 and assigned lookup index 12. Together, the output confirms the configured table references; it does not prove packets have matched or crossed the switch. The iperf3 and packet-capture steps below verify actual forwarding.

## 3. Set up VLAN 1 and PCP 4 for iperf3

Use a VLAN subinterface on each AM62P. On AM62P-1, Linux socket priority 0 is mapped to VLAN PCP 4 by `egress-qos-map 0:4`. This is why iperf3 traffic sent through `eth0.1` matches the example's PCP 4 setting. `ip link` supports VLAN egress QoS maps; see the [Linux `ip link` manual](https://linuxman7.org/linux/man-pages/man8/ip-link.8.html).

Check that iperf3 is installed on both boards:

```sh
iperf3 --version
```

If it is missing, install it through your AM62P Linux image's package manager or include it in the image build.

First, on **AM62P-2**, make its Ethernet MAC match the destination MAC installed by the example. Use the actual receiver interface name in place of `eth0`:

```sh
sudo ip link set dev eth0 down
sudo ip link set dev eth0 address 00:00:00:00:22:22
sudo ip link set dev eth0 up
sudo ip link add link eth0 name eth0.1 type vlan id 1
sudo ip address add 192.0.2.2/24 dev eth0.1
sudo ip link set dev eth0.1 up
```

Then, on **AM62P-1**, create the sender VLAN interface and map PCP 4:

```sh
sudo ip link add link eth0 name eth0.1 type vlan id 1 egress-qos-map 0:4
sudo ip address add 192.0.2.1/24 dev eth0.1
sudo ip link set dev eth0.1 up
sudo ip neigh replace 192.0.2.2 lladdr 00:00:00:00:22:22 nud permanent dev eth0.1
```

Confirm the VLAN interfaces and sender's PCP map:

```sh
ip -details link show dev eth0.1
ip address show dev eth0.1
ip neigh show dev eth0.1
```

The static neighbor entry makes AM62P-1 send Ethernet frames to the MAC address that the switch stream entry matches, without depending on ARP learning for the test.

## 4. Start iperf3 and capture the packets

On **AM62P-2**, start the iperf3 server in one console:

```sh
iperf3 -s -B 192.0.2.2
```

In another AM62P-2 console, capture the received UDP test traffic:

```sh
sudo tcpdump -i eth0.1 -nn 'udp port 5201'
```

To inspect the VLAN tag and PCP on the physical interface as well, run:

```sh
sudo tcpdump -i eth0 -e -nn -vvv 'vlan 1'
```

Depending on RX VLAN offload, the physical-interface capture may show the tag differently or omit it. The VLAN-interface capture is the first check for received IP traffic.

On **AM62P-1**, send a modest UDP load with 500-byte UDP payloads. The IP packet is about 528 bytes, below the configured 850-byte maximum SDU:

```sh
iperf3 -c 192.0.2.2 -B 192.0.2.1 -u -b 1M -l 500 -t 10 -i 1
```

The `-u` option selects UDP, `-b 1M` requests 1 Mbit/s, `-l 500` sets the UDP data length, and `-t 10` runs for ten seconds. These options are documented in the [iperf3 command reference](https://software.es.net/iperf/invoking.html).

### Expected result

- The application reports successful PSFP setup and a stream lookup entry whose receive-filter index is valid.
- AM62P-2's iperf3 server reports received UDP data.
- AM62P-1's client reports a bitrate near the requested 1 Mbit/s. Actual throughput and loss depend on the board, driver, switch, and link.
- `tcpdump` on `eth0.1` sees UDP packets from `192.0.2.1` to `192.0.2.2`. The physical capture should show VLAN ID 1 and PCP 4 when the NIC exposes the tag to packet capture.

You can also test TCP forwarding with:

```sh
iperf3 -c 192.0.2.2 -B 192.0.2.1 -t 10 -i 1
```

Start the same server on AM62P-2. TCP is useful for throughput, while the UDP command with a fixed `-l` is easier to use for PSFP frame-size checks.

## 5. Try negative cases

Run the capture continuously and change one field at a time:

- Change the sender map to `egress-qos-map 0:3` (recreate `eth0.1` if the installed `ip` command cannot modify the map) to test a PCP mismatch.
- Recreate the sender VLAN interface with VLAN ID 2 to test a VLAN mismatch. The receiver needs a corresponding VLAN 2 interface if you want to observe traffic that is forwarded by other switch rules.
- Change the destination MAC installed by `EX_Configure_8021Qcc_Stream()` to test a destination mismatch, then rebuild and reconfigure the switch.

The changed frame should no longer match this configured stream/filter combination. Whether it is dropped or forwarded by other switch rules depends on the rest of the bridge/VLAN configuration; don't treat absence from this one test flow as proof of a PSFP drop counter increment.

To test oversize blocking, first change the sample configuration in `EX_ses_example_app.c` from:

```c
sFilterConfig.m_ucBlockOversizeFrame = 0U;
```

to:

```c
sFilterConfig.m_ucBlockOversizeFrame = 1U;
```

Rebuild and configure the switch again, then send matching UDP datagrams with 900-byte payloads:

```sh
iperf3 -c 192.0.2.2 -B 192.0.2.1 -u -b 1M -l 900 -t 10 -i 1
```

The server should report loss if oversized matching packets are blocked. The current status printer reports filter state, not PSFP packet counters. Use the SES PSFP statistics API or add a DP wrapper for `SES_PSFP_GetStats()` if you need explicit pass/drop counter output. Reset or clean up the previous filter and stream entries before repeating setup so the switch tables don't fill with duplicate entries.

## 6. Troubleshooting

- **`DP_TSN_Init()` fails:** check `config.json`, `/dev/spidev*`, SPI wiring, GPIO/reset wiring, and user permissions. Run the app with the permissions required to access the SPI and GPIO devices.
- **Filter allocation/configuration fails:** confirm switch firmware supports PSFP, the port map is valid, and the SES device initialization completed.
- **Stream entry fails:** confirm the PSFP function ran first and returned success. Check that the VLAN ID is valid and the stream-table entry is not already exhausted.
- **No carrier:** check the selected interface, cable, switch port, and PHY negotiation (`ethtool eth0`).
- **No frame reaches AM62P-2:** confirm the physical wiring is on the switch ports used by the code, especially egress map `0x08`; check the destination MAC and VLAN; verify the capture interface and link; check for other VLAN/forwarding rules.
- **iperf3 server doesn't start:** check that `iperf3` is installed and that the server is bound to `192.0.2.2` on `eth0.1`.
- **iperf3 client cannot connect:** check both VLAN interface addresses, the static neighbor entry, the switch egress path, and TCP/UDP port 5201 firewall rules.
- **VLAN tag isn't visible in capture:** verify the sender VLAN interface using `ip -details link show eth0.1`; if supported by the NIC driver, temporarily disable VLAN offload with `ethtool -K eth0 txvlan off rxvlan off`.

## References

- [AM62P SK EVM User's Guide](https://www.ti.com/lit/ug/spruja2b/spruja2b.pdf) — board Ethernet ports and hardware.
- [Linux `ip link` manual](https://linuxman7.org/linux/man-pages/man8/ip-link.8.html) — VLAN link setup and egress QoS maps.
- [iperf3 command reference](https://software.es.net/iperf/invoking.html) — server/client, UDP, bind-address, rate, length, and duration options.
