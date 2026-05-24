#include "CommandRunner.h"
#include "AgentConfig.h"
#include "json.hpp"
#include <openssl/hmac.h>
#include <openssl/evp.h>
#include <iomanip>
#include <sstream>
#include <unistd.h>
#include <sys/wait.h>
#include <chrono>
#include <cstring>

using json = nlohmann::json;

std::string base64Encode(const std::string& data) {
    BIO *bio, *b64;
    char *ptr;
    long len;

    b64 = BIO_new(BIO_f_base64());
    bio = BIO_new(BIO_s_mem());
    bio = BIO_push(b64, bio);

    BIO_set_flags(b64, BIO_FLAGS_BASE64_NO_NL);
    BIO_write(bio, data.c_str(), data.length());
    BIO_flush(bio);
    
    len = BIO_get_mem_data(bio, &ptr);
    std::string result(ptr, len);

    BIO_free_all(bio);
    return result;
}

std::string hmacSha256(const std::string& data, const std::string& key) {
    unsigned char hash[EVP_MAX_MD_SIZE];
    unsigned int length = 0;
    
    HMAC(EVP_sha256(), 
         key.c_str(), key.length(), 
         reinterpret_cast<const unsigned char*>(data.c_str()), data.length(), 
         hash, &length);
         
    std::stringstream ss;
    for (unsigned int i = 0; i < length; ++i) {
        ss << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(hash[i]);
    }
    std::string hexStr = ss.str();
    
    // In backend we base64 encoded the hex string. So we do the same here.
    return base64Encode(hexStr);
}

std::string CommandRunner::execute(const std::string& bodyStr, const std::string& tokenHeader) {
    std::string expectedToken = hmacSha256(bodyStr, AgentConfig::getInstance().getAgentToken());
    
    if (tokenHeader != expectedToken) {
        json err = {{"error", "Unauthorized"}};
        return err.dump();
    }

    json body;
    try {
        body = json::parse(bodyStr);
    } catch (...) {
        json err = {{"error", "Invalid JSON"}};
        return err.dump();
    }

    std::string cmd = body.value("command", "");
    std::vector<std::string> args;
    if (body.contains("args") && body["args"].is_array()) {
        for (auto& a : body["args"]) args.push_back(a.get<std::string>());
    }

    std::string bin;
    if (cmd == "df") bin = "/bin/df";
    else if (cmd == "free") bin = "/usr/bin/free";
    else if (cmd == "ps_aux") bin = "/bin/ps";
    else if (cmd == "netstat") bin = "/bin/ss";
    else if (cmd == "dmesg_tail") bin = "/bin/dmesg";
    else if (cmd == "top_snapshot") bin = "/usr/bin/top";
    else if (cmd == "systemctl_status") bin = "/bin/systemctl";
    else {
        json err = {{"error", "Command not whitelisted"}};
        return err.dump();
    }

    int pipe_out[2];
    int pipe_err[2];
    if (pipe(pipe_out) == -1 || pipe(pipe_err) == -1) {
        json err = {{"error", "Pipe failed"}};
        return err.dump();
    }

    auto start_time = std::chrono::steady_clock::now();

    pid_t pid = fork();
    if (pid == -1) {
        json err = {{"error", "Fork failed"}};
        return err.dump();
    } else if (pid == 0) {
        close(pipe_out[0]);
        close(pipe_err[0]);
        dup2(pipe_out[1], STDOUT_FILENO);
        dup2(pipe_err[1], STDERR_FILENO);
        close(pipe_out[1]);
        close(pipe_err[1]);

        std::vector<char*> c_args;
        c_args.push_back(strdup(bin.c_str()));
        for (const auto& a : args) c_args.push_back(strdup(a.c_str()));
        c_args.push_back(nullptr);

        execvp(bin.c_str(), c_args.data());
        exit(127);
    } else {
        close(pipe_out[1]);
        close(pipe_err[1]);

        std::string stdout_str, stderr_str;
        char buffer[4096];
        ssize_t bytes_read;

        // Simplistic reading without select/poll. Real code would use select.
        while ((bytes_read = read(pipe_out[0], buffer, sizeof(buffer)-1)) > 0) {
            buffer[bytes_read] = '\0';
            stdout_str += buffer;
        }
        while ((bytes_read = read(pipe_err[0], buffer, sizeof(buffer)-1)) > 0) {
            buffer[bytes_read] = '\0';
            stderr_str += buffer;
        }

        close(pipe_out[0]);
        close(pipe_err[0]);

        int status;
        waitpid(pid, &status, 0);

        auto end_time = std::chrono::steady_clock::now();
        int duration_ms = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time).count();

        int exit_code = WIFEXITED(status) ? WEXITSTATUS(status) : -1;

        json ret = {
            {"stdout", stdout_str},
            {"stderr", stderr_str},
            {"exit_code", exit_code},
            {"duration_ms", duration_ms}
        };
        return ret.dump();
    }
}
