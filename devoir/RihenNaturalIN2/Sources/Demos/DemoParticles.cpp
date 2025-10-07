#include "DemoParticles.h"
#include "Core/Log.h"

#include <fstream>
#include <sstream>
#include <algorithm>
#include <chrono>

namespace nkentseu {

    // FireProperties methods
    void DemoParticles::FireProperties::LoadFromArgs(const std::vector<std::string>& args) {
        for (size_t i = 0; i < args.size(); ++i) {
            if (args[i] == "--fire-color-start" && i + 1 < args.size()) {
                fireStartColor = ParseColor(args[++i]);
            }
            else if (args[i] == "--fire-color-mid" && i + 1 < args.size()) {
                fireMidColor = ParseColor(args[++i]);
            }
            else if (args[i] == "--fire-color-end" && i + 1 < args.size()) {
                fireEndColor = ParseColor(args[++i]);
            }
            else if (args[i] == "--particle-count" && i + 1 < args.size()) {
                particleCount = std::stoi(args[++i]);
            }
            else if (args[i] == "--spawn-rate" && i + 1 < args.size()) {
                spawnRate = std::stof(args[++i]);
            }
            else if (args[i] == "--min-size" && i + 1 < args.size()) {
                minSize = std::stof(args[++i]);
            }
            else if (args[i] == "--max-size" && i + 1 < args.size()) {
                maxSize = std::stof(args[++i]);
            }
            else if (args[i] == "--min-life" && i + 1 < args.size()) {
                minLife = std::stof(args[++i]);
            }
            else if (args[i] == "--max-life" && i + 1 < args.size()) {
                maxLife = std::stof(args[++i]);
            }
            else if (args[i] == "--upward-force" && i + 1 < args.size()) {
                upwardForce = std::stof(args[++i]);
            }
            else if (args[i] == "--horizontal-spread" && i + 1 < args.size()) {
                horizontalSpread = std::stof(args[++i]);
            }
            else if (args[i] == "--turbulence" && i + 1 < args.size()) {
                turbulence = std::stof(args[++i]);
            }
            else if (args[i] == "--growth-factor" && i + 1 < args.size()) {
                growthFactor = std::stof(args[++i]);
            }
            else if (args[i] == "--fire-source-x" && i + 1 < args.size()) {
                fireSource.x = std::stof(args[++i]);
            }
            else if (args[i] == "--fire-source-y" && i + 1 < args.size()) {
                fireSource.y = std::stof(args[++i]);
            }
            else if (args[i] == "--source-width" && i + 1 < args.size()) {
                sourceWidth = std::stof(args[++i]);
            }
            else if (args[i] == "--enable-smoke") {
                enableSmoke = true;
            }
            else if (args[i] == "--disable-smoke") {
                enableSmoke = false;
            }
            else if (args[i] == "--enable-flickering") {
                enableFlickering = true;
            }
            else if (args[i] == "--disable-flickering") {
                enableFlickering = false;
            }
            else if (args[i] == "--enable-wind") {
                enableWind = true;
            }
            else if (args[i] == "--disable-wind") {
                enableWind = false;
            }
            else if (args[i] == "--wind-strength" && i + 1 < args.size()) {
                windStrength = std::stof(args[++i]);
                enableWind = true;
            }
            else if (args[i] == "--fire-config" && i + 1 < args.size()) {
                LoadFromConfigFile(args[++i]);
            }
            else if (args[i] == "--fire-intensity" && i + 1 < args.size()) {
                float intensity = std::stof(args[++i]);
                upwardForce = 50.0f + intensity * 50.0f;
                turbulence = 10.0f + intensity * 10.0f;
                particleCount = static_cast<int>(500 * intensity);
            }
        }
    }

    void DemoParticles::FireProperties::LoadFromConfigFile(const std::string& configPath) {
        std::ifstream file(configPath);
        if (!file.is_open()) {
            Log.Warning("Cannot open fire config file: {0}", configPath);
            return;
        }
        
        std::string line;
        while (std::getline(file, line)) {
            ParseConfigLine(line);
        }
        file.close();
        
        Log.Info("Loaded fire configuration from: {0}", configPath);
    }

    void DemoParticles::FireProperties::ParseConfigLine(const std::string& line) {
        std::string trimmed = Trim(line);
        if (trimmed.empty() || trimmed[0] == '#') return;
        
        size_t equalsPos = trimmed.find('=');
        if (equalsPos == std::string::npos) return;
        
        std::string key = Trim(trimmed.substr(0, equalsPos));
        std::string value = Trim(trimmed.substr(equalsPos + 1));
        
        std::transform(key.begin(), key.end(), key.begin(), ::tolower);
        
        try {
            if (key == "firestartcolor" || key == "startcolor") {
                fireStartColor = ParseColor(value);
            }
            else if (key == "firemidcolor" || key == "midcolor") {
                fireMidColor = ParseColor(value);
            }
            else if (key == "fireendcolor" || key == "endcolor") {
                fireEndColor = ParseColor(value);
            }
            else if (key == "particlecount") {
                particleCount = std::stoi(value);
            }
            else if (key == "spawnrate") {
                spawnRate = std::stof(value);
            }
            else if (key == "minsize") {
                minSize = std::stof(value);
            }
            else if (key == "maxsize") {
                maxSize = std::stof(value);
            }
            else if (key == "minlife") {
                minLife = std::stof(value);
            }
            else if (key == "maxlife") {
                maxLife = std::stof(value);
            }
            else if (key == "upwardforce") {
                upwardForce = std::stof(value);
            }
            else if (key == "horizontalspread") {
                horizontalSpread = std::stof(value);
            }
            else if (key == "turbulence") {
                turbulence = std::stof(value);
            }
            else if (key == "growthfactor") {
                growthFactor = std::stof(value);
            }
            else if (key == "firesourcex") {
                fireSource.x = std::stof(value);
            }
            else if (key == "firesourcey") {
                fireSource.y = std::stof(value);
            }
            else if (key == "sourcewidth") {
                sourceWidth = std::stof(value);
            }
            else if (key == "enablesmoke") {
                enableSmoke = (value == "true" || value == "1");
            }
            else if (key == "enableflickering") {
                enableFlickering = (value == "true" || value == "1");
            }
            else if (key == "enablewind") {
                enableWind = (value == "true" || value == "1");
            }
            else if (key == "windstrength") {
                windStrength = std::stof(value);
            }
        }
        catch (const std::exception& e) {
            Log.Warning("Error parsing config value '{0}': {1}", key, e.what());
        }
    }

    graphics::Color DemoParticles::FireProperties::ParseColor(const std::string& colorStr) {
        if (colorStr.size() == 7 && colorStr[0] == '#') {
            int r, g, b;
            sscanf(colorStr.c_str(), "#%02x%02x%02x", &r, &g, &b);
            return {static_cast<uint8_t>(r), static_cast<uint8_t>(g), static_cast<uint8_t>(b), 255};
        }
        return fireStartColor;
    }

    std::string DemoParticles::FireProperties::Trim(const std::string& str) {
        size_t start = str.find_first_not_of(" \t");
        if (start == std::string::npos) return "";
        
        size_t end = str.find_last_not_of(" \t");
        return str.substr(start, end - start + 1);
    }

    // DemoParticles methods
    DemoParticles::DemoParticles(const ApplicationProperties& props) 
        : Application(props), randomGenerator(std::random_device{}()), randomFloat(0.0f, 1.0f) {
        /* 
        fireProps.LoadFromArgs(props.commandLineArgs);
        
        if (!ConfigFileProvided(props.commandLineArgs)) {
            TryLoadDefaultConfig();
        }
        
        particles.reserve(fireProps.particleCount * 2);
        LogFireProperties(); */
    }

    void DemoParticles::Setup() {
        walker.push_back(math::Vector2(10,10));
       
    }

    void DemoParticles::Update(float deltaTime) {
        walker[0] += math::Vector2(math::Random::Range<int>(-1,1), math::Random::Range<int>(-1,1));
    }

    void DemoParticles::Draw() {
        // Implementation dépendante de votre moteur graphique
        Background(graphics::Color:: White);

        Stroke(graphics::Color(0,0,255,255));

        Fill(graphics::Color::White);

        int width = GetWindowWidth();
        int height = GetWindowHeight();
        int size = 30;

        int col = width/size;
        int row = height/size;

        for(int i=0; i<col;i++){
            for(int j=0;j<row;j++){
                Rect(math::Vector2(i*size, j*size), math::Vector2(size,size));
            }
        }

        Fill(graphics::Color::Red);

        for(auto walk : walker){
            Rect(math::Vector2(walk.x*size, walk.y*size), math::Vector2(size,size));
        }

    }
    




} // namespace nkentseu