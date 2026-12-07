#include "CsvCampusAdapter.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <fstream>
#include <locale>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace {

std::string trim(const std::string& s) {
    const auto notSpace = [](unsigned char c) { return std::isspace(c) == 0; };
    const auto first = std::find_if(s.begin(), s.end(), notSpace);
    const auto last = std::find_if(s.rbegin(), s.rend(), notSpace).base();
    return (first < last) ? std::string(first, last) : std::string();
}

std::string lower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return s;
}

std::vector<std::string> split(const std::string& line) {
    std::vector<std::string> fields;
    std::string current;
    for (char c : line) {
        if (c == ',') {
            fields.push_back(trim(current));
            current.clear();
        } else {
            current += c;
        }
    }
    fields.push_back(trim(current));
    return fields;
}

// Conversion independiente de la configuracion regional (siempre '.' decimal).
template <typename T>
bool parseNumber(const std::string& s, T& out) {
    if (s.empty()) {
        return false;
    }
    std::istringstream in(s);
    in.imbue(std::locale::classic());
    in >> out;
    if (in.fail()) {
        return false;
    }
    return in.peek() == std::char_traits<char>::eof();  // no deben sobrar caracteres
}

Result<EnergyCampus> fail(int lineNo, const std::string& message) {
    return Result<EnergyCampus>::failure("Linea " + std::to_string(lineNo) + ": " + message);
}

}  // namespace

Result<EnergyCampus> CsvCampusAdapter::load() const {
    std::ifstream file(path_);
    if (!file) {
        return Result<EnergyCampus>::failure("No se pudo abrir el archivo.");
    }
    return parse(file);
}

Result<EnergyCampus> CsvCampusAdapter::parse(std::istream& in) {
    struct Info {
        int id;
        double limit;
        std::string limitText;
    };

    EnergyCampus campus;
    std::map<std::string, Info> buildings;
    std::set<std::pair<int, int>> seen;  // (id de edificio, hora) para detectar duplicados

    std::string line;
    int lineNo = 0;
    bool headerSeen = false;
    int dataRows = 0;

    while (std::getline(in, line)) {
        ++lineNo;
        if (lineNo == 1 && line.compare(0, 3, "\xEF\xBB\xBF") == 0) {
            line.erase(0, 3);  // BOM UTF-8 (Excel lo agrega)
        }
        line = trim(line);
        if (line.empty() || line.front() == '#') {
            continue;
        }

        const std::vector<std::string> f = split(line);

        if (!headerSeen) {
            if (f.size() != 4 || lower(f[0]) != "edificio" || lower(f[1]) != "umbral_kwh" ||
                lower(f[2]) != "hora" || lower(f[3]) != "kwh") {
                return fail(lineNo, "encabezado invalido; se esperaba: edificio,umbral_kwh,hora,kwh");
            }
            headerSeen = true;
            continue;
        }

        if (f.size() != 4) {
            return fail(lineNo, "se esperaban 4 columnas y hay " + std::to_string(f.size()));
        }

        const std::string& name = f[0];
        if (name.empty()) {
            return fail(lineNo, "el nombre del edificio esta vacio");
        }

        double limit = 0.0;
        if (!parseNumber(f[1], limit) || !std::isfinite(limit) || limit <= 0.0) {
            return fail(lineNo, "umbral invalido '" + f[1] + "' (debe ser un numero > 0)");
        }
        int hour = 0;
        if (!parseNumber(f[2], hour) || hour < 0) {
            return fail(lineNo, "hora invalida '" + f[2] + "' (debe ser un entero >= 0)");
        }
        double kwh = 0.0;
        if (!parseNumber(f[3], kwh) || !std::isfinite(kwh) || kwh < 0.0) {
            return fail(lineNo, "consumo invalido '" + f[3] + "' (debe ser un numero >= 0)");
        }

        auto it = buildings.find(name);
        if (it == buildings.end()) {
            const int id = campus.addBuilding(name, limit);
            it = buildings.emplace(name, Info{id, limit, f[1]}).first;
        } else if (it->second.limit != limit) {
            return fail(lineNo, "el edificio '" + name + "' ya se declaro con umbral " +
                                    it->second.limitText);
        }

        if (!seen.insert({it->second.id, hour}).second) {
            return fail(lineNo, "lectura duplicada del edificio '" + name + "' en la hora " + f[2]);
        }
        if (!campus.addReading(it->second.id, hour, kwh)) {
            return fail(lineNo, "no se pudo registrar la lectura");
        }
        ++dataRows;
    }

    if (!headerSeen) {
        return Result<EnergyCampus>::failure("El archivo esta vacio o no tiene encabezado.");
    }
    if (dataRows == 0) {
        return Result<EnergyCampus>::failure("El archivo no contiene lecturas.");
    }
    return Result<EnergyCampus>::success(std::move(campus));
}