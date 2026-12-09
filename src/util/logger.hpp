#ifndef SINGULARITY_LOGGER_HPP
#define SINGULARITY_LOGGER_HPP

#include <string_view>
#include <iostream>
#include <sstream>
#include <mutex>

namespace singularity {

class Log {
public:
    class Stream {
    public:
        explicit Stream(int level, std::string_view level_name, std::ostream& out = std::cout);

        Stream(const Stream&) = delete;
        Stream& operator=(const Stream&) = delete;

        ~Stream();

        template <typename T>
        Stream& operator<<(const T& value) {
            buffer << value;
            return *this;
        }

        Stream& operator<<(std::ostream& (*manip)(std::ostream&));
    
    private:
        int level;
        std::string level_name;
        std::ostream& out;
        std::ostringstream buffer;
        bool active = true;

        static std::mutex& mutex();
        static std::string formatTimestamp();
    };

    static Stream info()  { return Stream(0, "INFO",  std::cout); }
    static Stream warn()  { return Stream(1, "WARN",  std::clog); }
    static Stream error() { return Stream(2, "ERROR", std::cerr); }
    static Stream custom(std::string_view level) { return Stream(3, level, std::cout); }
};

}

#endif // SINGULARITY_LOGGER_HPP