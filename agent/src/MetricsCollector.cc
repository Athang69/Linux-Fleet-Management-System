#include "MetricsCollector.h"
#include <sstream>
#include <fstream>
#include <iostream>
#include <sys/vfs.h>
#include <unistd.h>
#include <vector>
#include <chrono>
#include <dirent.h>

std::string MetricsCollector::collect() {
    std::stringstream out;
    
    // CPU
    {
        std::ifstream f("/proc/stat");
        std::string line;
        while (std::getline(f, line)) {
            if (line.compare(0, 3, "cpu") == 0) {
                std::istringstream iss(line);
                std::string cpu;
                long user, nice, system, idle, iowait, irq, softirq, steal, guest, guest_nice;
                iss >> cpu >> user >> nice >> system >> idle >> iowait >> irq >> softirq >> steal >> guest >> guest_nice;
                
                // standardizing to clock ticks, to seconds divide by sysconf(_SC_CLK_TCK)
                double tick = (double)sysconf(_SC_CLK_TCK);
                
                out << "node_cpu_seconds_total{cpu=\"" << cpu << "\",mode=\"user\"} " << (user/tick) << "\n";
                out << "node_cpu_seconds_total{cpu=\"" << cpu << "\",mode=\"nice\"} " << (nice/tick) << "\n";
                out << "node_cpu_seconds_total{cpu=\"" << cpu << "\",mode=\"system\"} " << (system/tick) << "\n";
                out << "node_cpu_seconds_total{cpu=\"" << cpu << "\",mode=\"idle\"} " << (idle/tick) << "\n";
                out << "node_cpu_seconds_total{cpu=\"" << cpu << "\",mode=\"iowait\"} " << (iowait/tick) << "\n";
            } else if (line.compare(0, 13, "procs_running") == 0) {
                std::istringstream iss(line);
                std::string k; long v; iss >> k >> v;
                out << "node_procs_running " << v << "\n";
            } else if (line.compare(0, 13, "procs_blocked") == 0) {
                std::istringstream iss(line);
                std::string k; long v; iss >> k >> v;
                out << "node_procs_blocked " << v << "\n";
            }
        }
    }

    // Memory
    {
        std::ifstream f("/proc/meminfo");
        std::string line;
        while (std::getline(f, line)) {
            std::istringstream iss(line);
            std::string key;
            long val;
            std::string unit;
            if (iss >> key >> val) {
                iss >> unit;
                if (key.back() == ':') key.pop_back();
                
                if (unit == "kB") val *= 1024;
                
                if (key == "MemTotal" || key == "MemAvailable" || key == "MemFree" || 
                    key == "Buffers" || key == "Cached" || key == "SwapTotal" || key == "SwapFree") {
                    out << "node_memory_" << key << "_bytes " << val << "\n";
                }
            }
        }
    }

    // Diskstats
    {
        std::ifstream f("/proc/diskstats");
        std::string line;
        while (std::getline(f, line)) {
            std::istringstream iss(line);
            int major, minor;
            std::string dev;
            long r_comp, r_merg, s_read, ms_read, w_comp, w_merg, s_writ, ms_writ, ios_prog, ms_io, ms_w_io;
            if (iss >> major >> minor >> dev >> r_comp >> r_merg >> s_read >> ms_read >> w_comp >> w_merg >> s_writ >> ms_writ >> ios_prog >> ms_io >> ms_w_io) {
                if (dev.compare(0, 4, "loop") == 0 || dev.compare(0, 3, "ram") == 0) continue;
                
                out << "node_disk_read_bytes_total{device=\"" << dev << "\"} " << (s_read * 512) << "\n";
                out << "node_disk_written_bytes_total{device=\"" << dev << "\"} " << (s_writ * 512) << "\n";
                out << "node_disk_io_time_seconds_total{device=\"" << dev << "\"} " << (ms_io / 1000.0) << "\n";
            }
        }
    }

    // Filesystem
    {
        std::ifstream f("/proc/mounts");
        std::string line;
        while (std::getline(f, line)) {
            std::istringstream iss(line);
            std::string dev, mount, type, opts;
            int freq, passno;
            if (iss >> dev >> mount >> type >> opts >> freq >> passno) {
                if (type == "tmpfs" || type == "devtmpfs" || type == "sysfs" || type == "proc" || type == "cgroup" || type == "overlay" || type == "aufs" || type == "cgroup2" || type == "mqueue" || type == "pstore" || type == "bpf" || type == "autofs" || type == "hugetlbfs" || type == "debugfs" || type == "tracefs" || type == "securityfs" || type == "configfs" || type == "efivarfs") continue;
                
                struct statfs s;
                if (statfs(mount.c_str(), &s) == 0) {
                    out << "node_filesystem_size_bytes{mountpoint=\"" << mount << "\",fstype=\"" << type << "\"} " << (s.f_blocks * s.f_frsize) << "\n";
                    out << "node_filesystem_avail_bytes{mountpoint=\"" << mount << "\",fstype=\"" << type << "\"} " << (s.f_bavail * s.f_frsize) << "\n";
                    out << "node_filesystem_free_bytes{mountpoint=\"" << mount << "\",fstype=\"" << type << "\"} " << (s.f_bfree * s.f_frsize) << "\n";
                }
            }
        }
    }

    // Network
    {
        std::ifstream f("/proc/net/dev");
        std::string line;
        std::getline(f, line); // skip header
        std::getline(f, line); // skip header
        while (std::getline(f, line)) {
            std::istringstream iss(line);
            std::string iface;
            long rx_b, rx_p, rx_e, rx_d, rx_f, rx_fr, rx_c, rx_m;
            long tx_b, tx_p, tx_e, tx_d, tx_f, tx_col, tx_car, tx_co;
            iss >> iface;
            if (iface.back() == ':') iface.pop_back();
            if (iface == "lo") continue;
            
            if (iss >> rx_b >> rx_p >> rx_e >> rx_d >> rx_f >> rx_fr >> rx_c >> rx_m >> tx_b >> tx_p >> tx_e >> tx_d >> tx_f >> tx_col >> tx_car >> tx_co) {
                out << "node_network_receive_bytes_total{device=\"" << iface << "\"} " << rx_b << "\n";
                out << "node_network_transmit_bytes_total{device=\"" << iface << "\"} " << tx_b << "\n";
                out << "node_network_receive_packets_total{device=\"" << iface << "\"} " << rx_p << "\n";
                out << "node_network_transmit_packets_total{device=\"" << iface << "\"} " << tx_p << "\n";
                out << "node_network_receive_errs_total{device=\"" << iface << "\"} " << rx_e << "\n";
                out << "node_network_transmit_errs_total{device=\"" << iface << "\"} " << tx_e << "\n";
            }
        }
    }

    // System (loadavg, uptime)
    {
        std::ifstream f("/proc/loadavg");
        double l1, l5, l15;
        if (f >> l1 >> l5 >> l15) {
            out << "node_load1 " << l1 << "\n";
            out << "node_load5 " << l5 << "\n";
            out << "node_load15 " << l15 << "\n";
        }
    }
    {
        std::ifstream f("/proc/uptime");
        double up, idl;
        if (f >> up >> idl) {
            auto now = std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now().time_since_epoch()).count();
            out << "node_boot_time_seconds " << (now - (long)up) << "\n";
        }
    }
    {
        std::ifstream f("/proc/sys/fs/file-nr");
        long alloc, unalloc, max;
        if (f >> alloc >> unalloc >> max) {
            out << "node_filefd_allocated " << alloc << "\n";
            out << "node_filefd_maximum " << max << "\n";
        }
    }

    // Thermal
    {
        DIR* dir = opendir("/sys/class/thermal");
        if (dir != nullptr) {
            struct dirent* ent;
            while ((ent = readdir(dir)) != nullptr) {
                std::string name(ent->d_name);
                if (name.compare(0, 12, "thermal_zone") == 0) {
                    std::ifstream ft("/sys/class/thermal/" + name + "/temp");
                    std::ifstream fty("/sys/class/thermal/" + name + "/type");
                    long temp;
                    std::string type;
                    if (ft >> temp && fty >> type) {
                        std::string zone = name.substr(12);
                        out << "node_thermal_zone_temp{zone=\"" << zone << "\",type=\"" << type << "\"} " << (temp / 1000.0) << "\n";
                    }
                }
            }
            closedir(dir);
        }
    }

    return out.str();
}
