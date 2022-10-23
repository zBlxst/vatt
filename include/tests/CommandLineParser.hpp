#ifndef _COMMAND_LINE_PARSER_HPP_
#define _COMMAND_LINE_PARSER_HPP_

#include <map>
#include <optional>
#include <string>

class CommandLineParser{
    private:
    std::map<std::string, std::optional<std::string>> values;

    public:
    void parse(int argc, char *argv[]);

    bool isSet(const std::string &name) const;
    
    template<typename T>
    const T getValue(const std::string &name) const;
    
    template<typename T>
    const T optValue(const std::string &name, const T &defaultValue) const;
};

#endif