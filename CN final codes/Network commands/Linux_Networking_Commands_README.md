# Linux Networking Commands -- Complete README

A practical reference for inspecting, configuring, troubleshooting, and
monitoring networks on Linux.

This guide covers all 24 commands:

`ifconfig`, `ip`, `ip a`, `ip route`, `traceroute`, `tracepath`, `ping`,
`netstat -a`, `netstat -r`, `ss`, `dig`, `nslookup`, `route`, `host`,
`arp`, `iwconfig`, `hostname`, `curl -O`, `wget`, `mtr`, `whois`,
`ifplugstatus`, `iftop`, and `tcpdump`.

> **Important:** Some commands are legacy utilities and may not be
> installed by default. On Ubuntu/Debian, install common tools with:
>
> ``` bash
> sudo apt update
> sudo apt install net-tools iproute2 traceroute iputils-tracepath iputils-ping dnsutils curl wget mtr-tiny whois ifplugd iftop tcpdump wireless-tools
> ```
>
> Package availability and names can vary by distribution. `sudo` is
> required for some configuration and packet-capture operations. Run
> configuration commands carefully: they can disconnect your network.

------------------------------------------------------------------------

## Table of contents

1.  [Linux networking basics](#1-linux-networking-basics)
2.  [Interface and IP configuration](#2-interface-and-ip-configuration)
    -   [ifconfig](#21-ifconfig)
    -   [ip](#22-ip)
    -   [ip a](#23-ip-a)
    -   [hostname](#24-hostname)
3.  [Routing and path discovery](#3-routing-and-path-discovery)
    -   [ip route](#31-ip-route)
    -   [route](#32-route)
    -   [traceroute](#33-traceroute)
    -   [tracepath](#34-tracepath)
4.  [Connectivity testing](#4-connectivity-testing)
    -   [ping](#41-ping)
    -   [mtr](#42-mtr)
5.  [Sockets and network
    connections](#5-sockets-and-network-connections)
    -   [netstat -a](#51-netstat--a)
    -   [netstat -r](#52-netstat--r)
    -   [ss](#53-ss)
6.  [DNS and domain information](#6-dns-and-domain-information)
    -   [dig](#61-dig)
    -   [nslookup](#62-nslookup)
    -   [host](#63-host)
    -   [whois](#64-whois)
7.  [ARP and wireless networking](#7-arp-and-wireless-networking)
    -   [arp](#71-arp)
    -   [iwconfig](#72-iwconfig)
8.  [Downloading files](#8-downloading-files)
    -   [curl -O](#81-curl--o)
    -   [wget](#82-wget)
9.  [Network link and traffic
    monitoring](#9-network-link-and-traffic-monitoring)
    -   [ifplugstatus](#91-ifplugstatus)
    -   [iftop](#92-iftop)
    -   [tcpdump](#93-tcpdump)
10. [How to troubleshoot a
    connection](#10-how-to-troubleshoot-a-connection)
11. [Quick command reference](#11-quick-command-reference)
12. [Safety and practical notes](#12-safety-and-practical-notes)

------------------------------------------------------------------------

# 1. Linux networking basics

A Linux computer communicates over a network using network interfaces,
IP addresses, routes, DNS, and transport protocols.

-   **Network interface:** A logical or physical connection to a
    network, such as Ethernet or Wi-Fi.
-   **IP address:** A network-layer address used to identify a
    device/interface.
-   **MAC address:** A link-layer address associated with a network
    interface.
-   **Subnet/prefix:** Describes which IP addresses belong to a network.
    For example, `/24` corresponds to `255.255.255.0` for IPv4.
-   **Default gateway:** The router to which traffic is sent when no
    more-specific route matches.
-   **DNS:** The Domain Name System, which translates names such as
    `google.com` into IP addresses.
-   **Port:** A transport-layer endpoint used by TCP or UDP
    applications.
-   **Socket:** A communication endpoint, commonly identified by
    protocol, IP address, and port.
-   **Hop:** A router or Layer 3 device traversed by a packet.
-   **MTU:** Maximum Transmission Unit, the largest packet payload unit
    supported by a link at a given layer.

Commands such as `ip`, `ss`, and `tcpdump` are part of the modern Linux
networking toolkit. Commands such as `ifconfig`, `route`, `arp`, and
`netstat` are older tools that remain useful on many systems.

# 2. Interface and IP configuration

## 2.1 `ifconfig`

### Purpose

`ifconfig` means **interface configuration**. It displays or configures
network interfaces, including their IP addresses, netmasks, broadcast
addresses, and link-layer addresses.

It is part of the older `net-tools` package. Modern Linux systems
generally prefer the `ip` command.

### Syntax

``` bash
ifconfig [interface] [options]
```

### Examples

Show active interfaces:

``` bash
ifconfig
```

Show all interfaces, including inactive ones:

``` bash
ifconfig -a
```

Show one interface:

``` bash
ifconfig eth0
```

Bring an interface up:

``` bash
sudo ifconfig eth0 up
```

Bring an interface down:

``` bash
sudo ifconfig eth0 down
```

Assign an IPv4 address:

``` bash
sudo ifconfig eth0 192.168.1.20 netmask 255.255.255.0
```

### Understanding typical output

``` text
eth0: flags=4163<UP,BROADCAST,RUNNING,MULTICAST>
      inet 192.168.1.20
      netmask 255.255.255.0
      broadcast 192.168.1.255
      ether 00:1a:2b:3c:4d:5e
```

-   `eth0`: Interface name. Actual names may be `enp0s3`, `ens33`,
    `wlan0`, etc.
-   `UP`: Interface is administratively enabled.
-   `RUNNING`: The interface reports an active running/carrier state,
    depending on the driver.
-   `inet`: IPv4 address.
-   `netmask`: IPv4 subnet mask.
-   `broadcast`: IPv4 broadcast address.
-   `ether`: MAC address.

### When to use it

Use `ifconfig` to inspect or perform basic legacy interface
configuration. Prefer `ip address` and `ip link` on modern systems.

------------------------------------------------------------------------

## 2.2 `ip`

### Purpose

`ip` is the modern command for inspecting and managing Linux network
interfaces, addresses, routes, and neighbor entries. It is provided by
`iproute2`.

### General syntax

``` bash
ip [options] object command
```

Common objects:

-   `link`: Network devices and link state.
-   `address` or `addr`: IP addresses.
-   `route`: Routing table.
-   `neigh`: Neighbor cache, including IPv4 ARP information.

### Examples

List network interfaces:

``` bash
ip link
```

Show IP addresses:

``` bash
ip address show
```

Show only IPv4 addresses:

``` bash
ip -4 address show
```

Show only IPv6 addresses:

``` bash
ip -6 address show
```

Bring an interface up or down:

``` bash
sudo ip link set dev eth0 up
sudo ip link set dev eth0 down
```

Add an address:

``` bash
sudo ip address add 192.168.1.20/24 dev eth0
```

Remove an address:

``` bash
sudo ip address del 192.168.1.20/24 dev eth0
```

Show neighbor entries:

``` bash
ip neigh
```

### Understanding `/24`

In `192.168.1.20/24`, `/24` is the prefix length. It means the first 24
bits identify the network. For a conventional IPv4 subnet, `/24` is
equivalent to netmask `255.255.255.0`.

### When to use it

Use `ip` for modern Linux network inspection and configuration. It
replaces much of the functionality of `ifconfig`, `route`, and `arp`.

------------------------------------------------------------------------

## 2.3 `ip a`

### Purpose

`ip a` is shorthand for `ip address`. It displays IP addresses assigned
to network interfaces.

### Syntax

``` bash
ip a
```

Equivalent commands:

``` bash
ip address
ip address show
```

### Example output

``` text
1: lo: <LOOPBACK,UP,LOWER_UP>
    inet 127.0.0.1/8
    inet6 ::1/128

2: eth0: <BROADCAST,MULTICAST,UP,LOWER_UP>
    inet 192.168.1.20/24
```

### Explanation

-   `lo`: Loopback interface.
-   `127.0.0.1`: IPv4 loopback address; traffic to it stays on the local
    machine.
-   `::1`: IPv6 loopback address.
-   `eth0`: Example Ethernet interface.
-   `192.168.1.20/24`: IPv4 address and prefix assigned to that
    interface.
-   `LOWER_UP`: The lower-layer link is operational.

Useful variations:

``` bash
ip -br address
ip -4 address
ip -6 address
```

`ip -br address` gives a compact, human-readable summary.

### When to use it

Use `ip a` when you need to quickly find your machine's IPv4/IPv6
addresses and identify which interfaces are enabled.

------------------------------------------------------------------------

## 2.4 `hostname`

### Purpose

`hostname` displays or temporarily sets the system's host name. A host
name is the human-readable name assigned to a computer.

### Examples

Display the current host name:

``` bash
hostname
```

Display the fully qualified domain name, if configured:

``` bash
hostname -f
```

Display the system's IP addresses associated with its host-name
resolution:

``` bash
hostname -I
```

Set a temporary host name until reboot or a later change:

``` bash
sudo hostname lab-pc
```

On systemd-based distributions, set a persistent static host name with:

``` bash
sudo hostnamectl set-hostname lab-pc
```

### Important distinction

A host name is not the same thing as an IP address. DNS or local host
configuration may map a host name to one or more IP addresses.

### When to use it

Use `hostname` to identify a machine, inspect its configured name, or
obtain addresses associated with the local host.

# 3. Routing and path discovery

## 3.1 `ip route`

### Purpose

`ip route` displays and manages the kernel's IP routing table. The
routing table tells Linux where to send packets based on their
destination IP address.

### Syntax

``` bash
ip route
```

### Example output

``` text
default via 192.168.1.1 dev eth0
192.168.1.0/24 dev eth0 proto kernel scope link src 192.168.1.20
```

### Explanation

-   `default`: Default route, used when no more-specific route matches.
-   `via 192.168.1.1`: Next-hop gateway/router.
-   `dev eth0`: Interface through which packets are sent.
-   `192.168.1.0/24`: Directly connected network.
-   `src 192.168.1.20`: Preferred source address for traffic using that
    route.

### Useful commands

Display all routes:

``` bash
ip route show
```

Display the default route:

``` bash
ip route show default
```

Ask the kernel which route it would use for a destination:

``` bash
ip route get 8.8.8.8
```

Add a route:

``` bash
sudo ip route add 10.10.0.0/16 via 192.168.1.1
```

Delete that route:

``` bash
sudo ip route del 10.10.0.0/16
```

### When to use it

Use `ip route` to inspect the default gateway, understand how traffic
leaves a network, and troubleshoot routing errors.

------------------------------------------------------------------------

## 3.2 `route`

### Purpose

`route` is a legacy `net-tools` command for displaying and modifying the
IPv4 routing table.

Modern Linux systems prefer `ip route`.

### Examples

Display the routing table:

``` bash
route
```

Display routes numerically, without resolving names:

``` bash
route -n
```

Add a default gateway (legacy syntax):

``` bash
sudo route add default gw 192.168.1.1
```

Delete a default gateway:

``` bash
sudo route del default
```

### Understanding output

A typical routing table contains:

-   `Destination`: Destination network or host.
-   `Gateway`: Next-hop router.
-   `Genmask`: Network mask.
-   `Flags`: Route properties.
-   `Metric`: Route preference/cost used by the routing implementation.
-   `Iface`: Interface used for the route.

### Common flags

-   `U`: Route is up.
-   `G`: Route uses a gateway.
-   `H`: Route is to a host rather than a network.

### When to use it

Use `route -n` when working with older Linux instructions or systems.
Prefer `ip route` for new work.

------------------------------------------------------------------------

## 3.3 `traceroute google.com`

### Purpose

`traceroute` discovers the Layer 3 path toward a destination by sending
probe packets with progressively increasing Time To Live (TTL) values.

Each router decreases the TTL. When it reaches zero, a router may return
an ICMP Time Exceeded message. This lets traceroute identify hops along
the path.

### Syntax

``` bash
traceroute [options] destination
```

Example:

``` bash
traceroute google.com
```

### Illustrative output

``` text
traceroute to google.com
 1  192.168.1.1       2.5 ms  2.3 ms  2.4 ms
 2  10.10.0.1         8.2 ms  8.0 ms  8.1 ms
 3  172.16.0.1       15.4 ms 15.1 ms 15.2 ms
 4  * * *
 5  destination       35.6 ms 35.2 ms 35.8 ms
```

This is example output, not a prediction of the path on every network.

### Explanation

-   Each numbered line is a hop.
-   The IP/host name identifies the responding router or destination.
-   Times are round-trip probe times in milliseconds.
-   Three times are commonly shown because traceroute sends multiple
    probes per hop.
-   `*` means a probe did not receive a response before timeout. It does
    not necessarily mean the router is broken; routers may filter or
    rate-limit diagnostic traffic.

### Useful options

Do not resolve hop IP addresses to names:

``` bash
traceroute -n google.com
```

Limit the maximum hop count:

``` bash
traceroute -m 10 google.com
```

Use ICMP Echo probes on implementations that support this option:

``` bash
traceroute -I google.com
```

Use TCP probes on implementations that support them:

``` bash
traceroute -T -p 443 google.com
```

### When to use it

Use traceroute to investigate where a route appears to stop or where
latency increases. A hop that does not respond is not, by itself, proof
of packet loss for normal application traffic.

------------------------------------------------------------------------

## 3.4 `tracepath google.com`

### Purpose

`tracepath` is a route-discovery tool similar to traceroute. It can also
report Path MTU information.

### Syntax

``` bash
tracepath google.com
```

### Illustrative output

``` text
 1?: [LOCALHOST] pmtu 1500
 1:  192.168.1.1
 2:  10.10.0.1
 3:  172.16.0.1
 4:  destination
     Resume: pmtu 1500
```

### Explanation

-   Hop lines show responding network devices along the path.
-   `pmtu` means Path Maximum Transmission Unit.
-   `1500` is an example MTU in bytes.
-   PMTU is the maximum packet size that can traverse the path without
    requiring fragmentation at the relevant IP layer.

### Difference between traceroute and tracepath

-   Both help discover network hops.
-   `traceroute` offers multiple probe types and more options.
-   `tracepath` is often simpler to run and can discover path MTU.
-   `tracepath` is commonly usable without root privileges.

### When to use it

Use `tracepath` to inspect the route and investigate MTU-related
problems, such as connections that stall when transferring larger
packets.

# 4. Connectivity testing

## 4.1 `ping google.com`

### Purpose

`ping` tests IP reachability by sending ICMP Echo Request messages and
waiting for ICMP Echo Replies. It also measures round-trip time.

### Syntax

``` bash
ping [options] destination
```

Example:

``` bash
ping google.com
```

### Illustrative output

``` text
PING google.com (142.250.183.14)
64 bytes from 142.250.183.14: icmp_seq=1 ttl=117 time=25.4 ms
64 bytes from 142.250.183.14: icmp_seq=2 ttl=117 time=24.8 ms
```

### Explanation

-   `64 bytes`: Reported response payload size.
-   `icmp_seq`: ICMP sequence number.
-   `ttl`: TTL value in the received packet.
-   `time`: Measured round-trip time in milliseconds.

### Useful options

Send exactly four requests:

``` bash
ping -c 4 google.com
```

Send requests at a two-second interval:

``` bash
ping -i 2 google.com
```

Set the ICMP data payload size to 100 bytes:

``` bash
ping -s 100 google.com
```

Ping an IP address directly, bypassing DNS lookup:

``` bash
ping -c 4 8.8.8.8
```

### Interpreting results

-   Replies with low, consistent times usually indicate responsive
    connectivity.
-   High or fluctuating times can indicate congestion, wireless
    interference, or a long route.
-   Packet loss can indicate congestion, filtering, or connectivity
    problems.
-   No reply does not always mean the destination is offline: ICMP may
    be blocked.

### When to use it

Use ping as a first connectivity check. Compare a known IP address with
a domain name to help distinguish basic IP connectivity problems from
DNS resolution problems.

------------------------------------------------------------------------

## 4.2 `mtr google.com`

### Purpose

`mtr` stands for **My Traceroute**. It combines traceroute-style hop
discovery with repeated probes and live statistics.

It helps examine latency and packet-loss observations at each hop over
time.

### Syntax

``` bash
mtr google.com
```

### Useful options

Display a report and exit after a fixed number of cycles:

``` bash
mtr -r -c 10 google.com
```

Do not resolve IP addresses to names:

``` bash
mtr -n google.com
```

Use ICMP Echo probes:

``` bash
mtr --icmp google.com
```

Use TCP probes, where supported:

``` bash
mtr --tcp -P 443 google.com
```

### Understanding common columns

-   `Loss%`: Percentage of probes to that hop that did not receive a
    response.
-   `Snt`: Number of probes sent.
-   `Last`: Most recent round-trip time.
-   `Avg`: Average round-trip time.
-   `Best`: Lowest observed round-trip time.
-   `Wrst`: Highest observed round-trip time.
-   `StDev`: Standard deviation of round-trip times.

### Important interpretation

A router may deprioritize diagnostic responses while forwarding normal
traffic correctly. If one intermediate hop shows loss but later hops and
the destination do not, that intermediate-hop loss may simply reflect
ICMP rate limiting.

### When to use it

Use MTR when you need repeated measurements rather than a single
traceroute snapshot.

# 5. Sockets and network connections

## 5.1 `netstat -a`

### Purpose

`netstat` means **Network Statistics**. It is a legacy tool that
displays network connections, listening sockets, interface statistics,
and routing information.

It is included in the `net-tools` package. Modern Linux systems
generally prefer `ss`.

### Syntax

``` bash
netstat [options]
```

### Example

Display all TCP and UDP sockets, including listening sockets:

``` bash
netstat -a
```

Show numeric addresses and ports:

``` bash
netstat -an
```

Show listening TCP sockets:

``` bash
netstat -ltn
```

Show listening UDP sockets:

``` bash
netstat -lun
```

Show process IDs and program names (may require elevated privileges):

``` bash
sudo netstat -tulpn
```

### Understanding common TCP states

-   `LISTEN`: A server socket is waiting for incoming connections.
-   `ESTABLISHED`: A TCP connection is established.
-   `TIME_WAIT`: A connection has closed and is waiting for the
    protocol's timeout period.
-   `CLOSE_WAIT`: The remote side has closed its connection; the local
    application has not fully closed its socket.
-   `SYN_SENT`: A connection request has been sent.
-   `SYN_RECV`: A connection request has been received and is being
    processed.

### Common options

-   `-a`: All sockets, including listening and non-listening.
-   `-t`: TCP sockets.
-   `-u`: UDP sockets.
-   `-l`: Listening sockets.
-   `-n`: Numeric addresses and ports.
-   `-p`: Show process information when permitted.
-   `-r`: Display the routing table.

### When to use it

Use `netstat -a` to inspect active and listening sockets, particularly
when following older networking tutorials.

------------------------------------------------------------------------

## 5.2 `netstat -r`

### Purpose

`netstat -r` displays the kernel's routing table.

### Syntax

``` bash
netstat -r
```

Display numeric addresses:

``` bash
netstat -rn
```

### Understanding the output

-   `Destination`: Destination network.
-   `Gateway`: Next-hop gateway.
-   `Genmask`: Network mask.
-   `Flags`: Route status and properties.
-   `Metric`: Route metric.
-   `Iface`: Interface used to reach the destination.

### Example

``` text
Destination     Gateway         Genmask         Flags  Iface
default         192.168.1.1     0.0.0.0         UG     eth0
192.168.1.0     0.0.0.0         255.255.255.0   U      eth0
```

Here, the default route sends traffic for other networks through
`192.168.1.1`.

### When to use it

Use `netstat -r` to view routes on systems with `net-tools`. Prefer
`ip route` on modern systems.

------------------------------------------------------------------------

## 5.3 `ss`

### Purpose

`ss` stands for **Socket Statistics**. It displays socket information
and is the modern, generally faster replacement for many `netstat`
operations.

### Syntax

``` bash
ss [options]
```

### Examples

Display sockets:

``` bash
ss
```

Display all sockets:

``` bash
ss -a
```

Display TCP sockets:

``` bash
ss -t
```

Display UDP sockets:

``` bash
ss -u
```

Display listening sockets:

``` bash
ss -l
```

Display listening TCP sockets with numeric ports:

``` bash
ss -ltn
```

Display listening TCP/UDP sockets and associated processes:

``` bash
sudo ss -tulpn
```

Show established TCP connections:

``` bash
ss -t state established
```

### Understanding common options

-   `-a`: All sockets.
-   `-t`: TCP.
-   `-u`: UDP.
-   `-l`: Listening sockets.
-   `-n`: Do not resolve service names or host names.
-   `-p`: Show associated processes where permissions allow.
-   `-4`: IPv4 sockets.
-   `-6`: IPv6 sockets.

### Example interpretation

If output contains:

``` text
LISTEN 0 128 0.0.0.0:22 0.0.0.0:*
```

It indicates a listening socket on port `22`, commonly used by SSH.
`0.0.0.0` means the socket is bound to all local IPv4 interfaces.

### When to use it

Use `ss` to find which ports are listening, inspect active connections,
and identify applications using network sockets.

# 6. DNS and domain information

DNS tools query the Domain Name System, which maps domain names to
records such as IPv4 addresses, IPv6 addresses, mail servers, and name
servers.

## 6.1 `dig google.com`

### Purpose

`dig` means **Domain Information Groper**. It is a flexible DNS lookup
tool used to query DNS records and inspect DNS responses.

### Syntax

``` bash
dig [options] domain [record-type]
```

### Examples

Look up a domain's DNS records:

``` bash
dig google.com
```

Show only the answer section:

``` bash
dig +short google.com
```

Look up an IPv4 address record:

``` bash
dig google.com A
```

Look up an IPv6 address record:

``` bash
dig google.com AAAA
```

Look up mail exchange records:

``` bash
dig google.com MX
```

Look up name servers:

``` bash
dig google.com NS
```

Look up text records:

``` bash
dig google.com TXT
```

Query a specific DNS server:

``` bash
dig @8.8.8.8 google.com
```

### Understanding the output

A normal `dig` response contains several sections:

-   `HEADER`: Query ID, response status, and flags.
-   `QUESTION SECTION`: The question sent to DNS.
-   `ANSWER SECTION`: Records returned as the answer.
-   `AUTHORITY SECTION`: Information about the authoritative zone.
-   `ADDITIONAL SECTION`: Extra records that may help resolve the
    answer.
-   `Query time`: Time taken to receive the response.
-   `SERVER`: DNS server that answered.

### Common DNS record types

-   `A`: Maps a name to an IPv4 address.
-   `AAAA`: Maps a name to an IPv6 address.
-   `MX`: Mail exchange servers.
-   `NS`: Authoritative name servers.
-   `CNAME`: Canonical name/alias.
-   `TXT`: Text records, often used for verification and email security.
-   `SOA`: Start of Authority record for a DNS zone.
-   `PTR`: Reverse DNS record.

### When to use it

Use `dig` for detailed DNS troubleshooting, record inspection, and
testing different DNS resolvers.

------------------------------------------------------------------------

## 6.2 `nslookup google.com`

### Purpose

`nslookup` means **Name Server Lookup**. It queries DNS to find
information about domain names and IP addresses.

### Syntax

``` bash
nslookup domain
```

### Example

``` bash
nslookup google.com
```

Illustrative output:

``` text
Server: 192.168.1.1
Address: 192.168.1.1#53

Name: google.com
Address: 142.250.183.14
```

### Explanation

-   `Server`: DNS resolver used for the query.
-   `Address`: IP address of that DNS server.
-   `Name`: Domain name queried.
-   `Address` under the answer: An address returned for the domain.

### Query a particular DNS server

``` bash
nslookup google.com 8.8.8.8
```

### Reverse lookup

``` bash
nslookup 8.8.8.8
```

This attempts to find a name associated with the IP address through
reverse DNS.

### Interactive mode

``` bash
nslookup
```

At the prompt, enter:

``` text
google.com
set type=MX
google.com
exit
```

### When to use it

Use `nslookup` for quick DNS checks and simple forward or reverse
lookups.

------------------------------------------------------------------------

## 6.3 `host google.com`

### Purpose

`host` is a simple DNS lookup utility. It translates host names to IP
addresses and can query specific DNS record types.

### Syntax

``` bash
host [options] domain
```

### Examples

Basic lookup:

``` bash
host google.com
```

IPv4 lookup:

``` bash
host -t A google.com
```

IPv6 lookup:

``` bash
host -t AAAA google.com
```

Mail server lookup:

``` bash
host -t MX google.com
```

Name server lookup:

``` bash
host -t NS google.com
```

Reverse lookup:

``` bash
host 8.8.8.8
```

Query a specific DNS server:

``` bash
host google.com 8.8.8.8
```

### When to use it

Use `host` when you want a concise DNS answer without the more extensive
output produced by `dig`.

------------------------------------------------------------------------

## 6.4 `whois google.com`

### Purpose

`whois` queries registration databases for information about a domain
name or IP address.

Depending on registry privacy policies and the database, results may
include:

-   Registrar.
-   Registration and expiry dates.
-   Domain status.
-   Name servers.
-   Registrant or organization details, if publicly available.
-   Registration contact information, if not redacted.

### Syntax

``` bash
whois domain
```

Example:

``` bash
whois google.com
```

Look up an IP address:

``` bash
whois 8.8.8.8
```

### Important note

WHOIS output depends on the registry and privacy rules. Some registries
use RDAP or provide limited/redacted information. WHOIS is not the same
as DNS: it provides registration information, not the domain's normal
DNS resolution result.

### When to use it

Use `whois` to investigate domain registration, registrar information,
and IP address allocation.

# 7. ARP and wireless networking

## 7.1 `arp`

### Purpose

`arp` stands for **Address Resolution Protocol**. The legacy `arp`
command displays or modifies the IPv4-to-MAC address mapping cache.

On a local IPv4 Ethernet network, ARP helps a computer discover the MAC
address associated with a local IPv4 address.

### Syntax

``` bash
arp [options]
```

### Examples

Display the ARP cache:

``` bash
arp
```

Display entries numerically:

``` bash
arp -n
```

Display the cache for a specific interface:

``` bash
arp -i eth0
```

Delete a neighbor entry (legacy syntax; use with care):

``` bash
sudo arp -d 192.168.1.1
```

### Example output

``` text
Address         HWtype  HWaddress           Flags Mask  Iface
192.168.1.1     ether   aa:bb:cc:dd:ee:ff   C           eth0
```

### Explanation

-   `Address`: IPv4 address.
-   `HWtype`: Hardware/link type, commonly Ethernet.
-   `HWaddress`: MAC address.
-   `Iface`: Interface associated with the entry.

### Modern alternative

``` bash
ip neigh
```

To inspect one neighbor:

``` bash
ip neigh show 192.168.1.1
```

### Important note

ARP is used for IPv4. IPv6 uses Neighbor Discovery Protocol (NDP), not
ARP.

### When to use it

Use `arp` or `ip neigh` to troubleshoot local IPv4 neighbor resolution
and inspect IP-to-MAC mappings.

------------------------------------------------------------------------

## 7.2 `iwconfig`

### Purpose

`iwconfig` is a legacy wireless configuration utility from the
`wireless-tools` package. It displays or configures wireless-specific
parameters on compatible interfaces.

### Syntax

``` bash
iwconfig
```

### Examples

Display wireless information:

``` bash
iwconfig
```

Inspect one wireless interface:

``` bash
iwconfig wlan0
```

Set a wireless interface's transmit power, where supported:

``` bash
sudo iwconfig wlan0 txpower 15
```

### Information it may display

-   Wireless interface name.
-   ESSID (wireless network name).
-   Operating mode.
-   Frequency/channel.
-   Access point MAC address.
-   Bit rate.
-   Signal quality.
-   Signal level.
-   Encryption status.

### Modern alternative

`iwconfig` is deprecated on many modern Linux systems. The `iw` utility
is preferred for low-level wireless inspection.

Examples:

``` bash
iw dev
iw dev wlan0 link
```

NetworkManager users can also inspect connections with:

``` bash
nmcli device status
nmcli device wifi list
```

### When to use it

Use `iwconfig` when working with older Linux wireless instructions or
compatible wireless drivers. Prefer `iw` or `nmcli` on modern systems.

# 8. Downloading files

## 8.1 `curl -O https://example.com/file.txt`

### Purpose

`curl` transfers data to or from URLs using protocols such as HTTP,
HTTPS, FTP, and others supported by the installed build.

The uppercase `-O` option saves the response using the remote file name
from the URL.

### Syntax

``` bash
curl -O URL
```

### Example

``` bash
curl -O https://example.com/file.txt
```

This attempts to save the downloaded content in a local file named
`file.txt` in the current directory.

### Useful options

Show response headers:

``` bash
curl -I https://example.com
```

Follow HTTP redirects:

``` bash
curl -L -O https://example.com/file.txt
```

Save using a chosen local name:

``` bash
curl -o downloaded.txt https://example.com/file.txt
```

Show progress and errors:

``` bash
curl -v https://example.com
```

Fail with a non-zero exit status for HTTP errors such as 404:

``` bash
curl -f -O https://example.com/file.txt
```

Combine redirect handling and HTTP failure handling:

``` bash
curl -fL -O https://example.com/file.txt
```

### Difference between `-O` and `-o`

-   `-O`: Use the remote file name.
-   `-o filename`: Use the local filename you specify.

### Important note

For reliable downloads, `-fL` is often useful because it follows
redirects and treats HTTP error responses as failures. Without `-f`,
curl can save an HTTP error page while still completing the transfer.

### When to use it

Use curl when downloading files, testing HTTP endpoints, inspecting
headers, or interacting with web APIs.

------------------------------------------------------------------------

## 8.2 `wget https://example.com/file.txt`

### Purpose

`wget` is a command-line utility for downloading files over HTTP, HTTPS,
and FTP.

It is designed for straightforward downloads and supports features such
as retries and recursive retrieval.

### Syntax

``` bash
wget URL
```

### Example

``` bash
wget https://example.com/file.txt
```

This downloads the file into the current directory, normally using the
remote file name.

### Useful options

Save under a different name:

``` bash
wget -O downloaded.txt https://example.com/file.txt
```

Continue an interrupted download, if the server supports it:

``` bash
wget -c https://example.com/file.txt
```

Run quietly:

``` bash
wget -q https://example.com/file.txt
```

Limit download speed:

``` bash
wget --limit-rate=500k https://example.com/file.txt
```

Retry a limited number of times:

``` bash
wget --tries=5 https://example.com/file.txt
```

### Difference between curl and wget

-   `curl` is versatile for transferring data and testing APIs; it
    supports many protocols and is often used in scripts.
-   `wget` is focused on downloading files and has convenient retry,
    resume, and recursive-download features.
-   `curl -O` and `wget URL` both commonly save using the remote file
    name.

### When to use it

Use wget for direct file downloads, resuming downloads, and scripted
retrieval of resources.

# 9. Network link and traffic monitoring

## 9.1 `ifplugstatus`

### Purpose

`ifplugstatus` checks whether a network interface detects a physical
link/carrier, where the hardware and driver expose that information.

It is particularly associated with wired Ethernet link detection.

### Syntax

``` bash
ifplugstatus
```

Check one interface:

``` bash
ifplugstatus eth0
```

### Possible results

Depending on the interface and driver, the tool may report:

-   Link detected.
-   Link not detected.
-   Link status cannot be determined.

### What does link detection mean?

For wired Ethernet, link detection indicates whether the interface
senses a physical Ethernet link, such as a cable connected to an active
switch port.

It does not prove that: - The interface has a valid IP address. - The
default gateway is reachable. - DNS works. - The internet is available.

### Modern alternatives

``` bash
ip link show
```

For many Ethernet devices:

``` bash
cat /sys/class/net/eth0/carrier
```

A value of `1` generally indicates carrier detected; `0` indicates no
carrier. The file may not be available or meaningful for every interface
type.

### When to use it

Use it to help diagnose a disconnected Ethernet cable or inactive switch
port.

------------------------------------------------------------------------

## 9.2 `iftop`

### Purpose

`iftop` is a real-time network bandwidth monitoring tool. It shows
traffic flows and estimates bandwidth usage between local and remote
hosts.

It is useful for identifying which network conversations are consuming
bandwidth.

### Syntax

``` bash
sudo iftop
```

Select a particular interface:

``` bash
sudo iftop -i eth0
```

Show numeric addresses instead of resolving host names:

``` bash
sudo iftop -n
```

Show numeric port numbers:

``` bash
sudo iftop -N
```

Show a text-mode report:

``` bash
sudo iftop -t
```

### Understanding the display

The display typically includes:

-   Local and remote host addresses.
-   Traffic direction.
-   Current transfer rate.
-   Short- and longer-window rate averages.
-   Aggregate bandwidth statistics.

Rates are commonly shown in bits per second with different time windows.

### Useful keyboard controls

While running interactively, available controls vary by version. Common
controls include:

-   `q`: Quit.
-   `n`: Toggle name resolution.
-   `N`: Toggle port-name resolution.
-   `p`: Pause or resume display updates on supported versions.

### Important note

`iftop` generally requires elevated privileges to capture interface
traffic. It observes traffic visible to the selected interface; it is
not automatically a complete view of every device on the network.

### When to use it

Use iftop to identify bandwidth-heavy network conversations and monitor
live traffic.

------------------------------------------------------------------------

## 9.3 `sudo tcpdump -i any`

### Purpose

`tcpdump` is a command-line packet analyzer. It captures packets visible
to a selected network interface and displays protocol-level details.

It is widely used for network troubleshooting and packet inspection.

### Syntax

``` bash
sudo tcpdump [options] -i interface [filter]
```

### Example 1: Capture packets on all supported interfaces

``` bash
sudo tcpdump -i any
```

The special interface name `any` captures on all interfaces supported by
the Linux packet-capture mechanism.

### Example 2: Capture packets on one interface

``` bash
sudo tcpdump -i eth0
```

### Example 3: Capture only ICMP packets

``` bash
sudo tcpdump -i any icmp
```

This is useful when observing ping traffic.

### Example 4: Capture DNS traffic

``` bash
sudo tcpdump -i any port 53
```

### Example 5: Capture traffic to or from a host

``` bash
sudo tcpdump -i any host 8.8.8.8
```

### Example 6: Capture TCP traffic

``` bash
sudo tcpdump -i any tcp
```

### Example 7: Capture traffic on port 443

``` bash
sudo tcpdump -i any port 443
```

### Example 8: Display numeric addresses and ports

``` bash
sudo tcpdump -i any -nn
```

`-nn` disables both host-name and service-name resolution.

### Example 9: Save captured packets to a file

``` bash
sudo tcpdump -i any -w capture.pcap
```

Stop the capture with `Ctrl+C`.

### Example 10: Read a saved capture

``` bash
tcpdump -r capture.pcap
```

### Example 11: Limit the number of packets

``` bash
sudo tcpdump -i any -c 20
```

### Example 12: Capture HTTP traffic on port 80

``` bash
sudo tcpdump -i any -nn port 80
```

### Understanding packet output

A typical line may look like:

``` text
IP 192.168.1.20.51524 > 142.250.183.14.443: Flags [S], seq 12345
```

-   `IP`: IPv4 packet.
-   `192.168.1.20`: Source IP address.
-   `51524`: Source port.
-   `>`: Direction from source to destination.
-   `142.250.183.14`: Destination IP address.
-   `443`: Destination port, commonly HTTPS.
-   `Flags [S]`: TCP SYN flag, normally used to initiate a TCP
    connection.
-   `seq`: TCP sequence number.

### Common TCP flags

-   `[S]`: SYN -- connection initiation.
-   `[S.]`: SYN-ACK -- response to a connection initiation.
-   `[.]`: ACK -- acknowledgment.
-   `[P.]`: PSH and ACK -- data delivery indication.
-   `[F.]`: FIN and ACK -- connection shutdown.
-   `[R]`: RST -- connection reset.

### Important options

-   `-i`: Select interface.
-   `-n`: Do not resolve host names.
-   `-nn`: Do not resolve host names or service names.
-   `-c`: Stop after capturing a specified number of packets.
-   `-w`: Write raw packets to a capture file.
-   `-r`: Read packets from a capture file.
-   `-v`, `-vv`, `-vvv`: Increase output detail.
-   `-s`: Set snapshot length, the number of bytes captured from each
    packet.

### Important security note

Packet captures may contain sensitive metadata and, for unencrypted
protocols, application data. Capture only traffic you are authorized to
inspect. HTTPS encrypts application content, although packet metadata
such as addresses, ports, and timing may still be visible.

### When to use it

Use tcpdump to investigate DNS queries, TCP handshakes, ICMP traffic,
retransmissions, connection failures, and other packet-level behavior.

------------------------------------------------------------------------

# 10. How to troubleshoot a connection

The following sequence is a practical starting point when a Linux
machine cannot access a website.

## Step 1: Check the network interfaces

``` bash
ip a
```

Confirm that the expected interface is present, enabled, and has an
appropriate IP address.

## Step 2: Check the default route

``` bash
ip route
```

Confirm that a default route exists when internet access is expected.

## Step 3: Test the local network

``` bash
ping -c 4 192.168.1.1
```

Replace the address with your actual gateway address from `ip route`.

If this fails, investigate the local interface, Wi-Fi/Ethernet link,
subnet, and gateway.

## Step 4: Test external IP connectivity

``` bash
ping -c 4 8.8.8.8
```

If the gateway responds but the external IP does not, investigate
routing, firewall rules, or upstream connectivity. Some networks block
ICMP, so a failed ping is not conclusive.

## Step 5: Test DNS resolution

``` bash
dig google.com
```

Or:

``` bash
nslookup google.com
```

If direct IP connectivity works but DNS lookups fail, investigate DNS
resolver configuration.

## Step 6: Test the application endpoint

``` bash
curl -I https://google.com
```

This tests an HTTP(S) request rather than only ICMP reachability.

## Step 7: Inspect the route

``` bash
traceroute google.com
```

Or:

``` bash
mtr -r -c 10 google.com
```

Use these to investigate the path and latency observations.

## Step 8: Inspect sockets

``` bash
ss -tulpn
```

Check whether the expected application is listening on the correct port.

## Step 9: Capture packets if needed

``` bash
sudo tcpdump -i any -nn 'port 53 or icmp'
```

This captures DNS and ICMP traffic, helping you determine whether
requests and replies are visible.

------------------------------------------------------------------------

# 11. Quick command reference

  -----------------------------------------------------------------------
  Command                             Main purpose
  ----------------------------------- -----------------------------------
  `ifconfig`                          Display or configure legacy network
                                      interfaces

  `ip`                                Modern network interface, address,
                                      route, and neighbor management

  `ip a`                              Display interface IP addresses

  `ip route`                          Display or modify the routing table

  `traceroute`                        Discover the route to a destination

  `tracepath`                         Discover route and path MTU

  `ping`                              Test IP reachability and round-trip
                                      time

  `netstat -a`                        Display all network sockets

  `netstat -r`                        Display routing table

  `ss`                                Inspect socket statistics and
                                      connections

  `dig`                               Perform detailed DNS queries

  `nslookup`                          Perform DNS lookups

  `route`                             Legacy routing-table management

  `host`                              Simple DNS lookup

  `arp`                               Inspect or modify the IPv4 ARP
                                      cache

  `iwconfig`                          Display/configure legacy wireless
                                      parameters

  `hostname`                          Display or set the host name

  `curl -O`                           Download a URL using its remote
                                      file name

  `wget`                              Download files from network URLs

  `mtr`                               Repeated route and latency analysis

  `whois`                             Query domain/IP registration
                                      databases

  `ifplugstatus`                      Check physical link status where
                                      supported

  `iftop`                             Monitor live bandwidth by network
                                      conversation

  `tcpdump`                           Capture and inspect network packets
  -----------------------------------------------------------------------

## Modern commands versus legacy commands

  Older command   Modern/preferred alternative
  --------------- ----------------------------------------------------
  `ifconfig`      `ip link`, `ip address`
  `route`         `ip route`
  `netstat`       `ss`
  `arp`           `ip neigh`
  `iwconfig`      `iw` (or `nmcli` for NetworkManager-managed Wi-Fi)

The older commands are still useful to recognize because they appear in
textbooks, lab manuals, and older Linux systems.

------------------------------------------------------------------------

# 12. Safety and practical notes

1.  **Use the correct interface name.** Do not assume every system has
    `eth0` or `wlan0`. Run `ip link` first.
2.  **Be careful with configuration commands.** Bringing an interface
    down, changing its address, or modifying routes can disconnect your
    session.
3.  **Use `sudo` only when needed.** Packet capture and some network
    configuration tasks require elevated permissions.
4.  **Do not assume a failed ping means a host is down.** Firewalls and
    network policies can block ICMP.
5.  **Do not assume an intermediate traceroute timeout means packet
    loss.** Routers may limit diagnostic responses.
6.  **Understand the difference between DNS and connectivity.** A domain
    lookup tests name resolution; pinging an IP tests a different part
    of the network stack.
7.  **Treat packet captures as sensitive.** They may expose private
    network information or unencrypted application data.
8.  **Check command availability.** Use `command -v command_name` to see
    whether a command is installed and available in your shell.

## Conclusion

These 24 Linux networking commands cover the major areas of network
administration:

-   Interface and IP configuration.
-   Routing and path discovery.
-   Connectivity testing.
-   Socket and port inspection.
-   DNS resolution and domain registration.
-   ARP and wireless diagnostics.
-   File downloading.
-   Link, bandwidth, and packet monitoring.

For modern Linux administration, become especially comfortable with
`ip`, `ip a`, `ip route`, `ping`, `ss`, `dig`, `curl`, `mtr`, and
`tcpdump`. These provide a strong foundation for practical networking
and troubleshooting.
