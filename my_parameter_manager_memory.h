#pragma once


class ParameterManagerMemory {
public:
    // Uniwersalny ZAPIS
    template <typename T>
    static void save(const char* prefix, int index, T value) {
        char key[20];
        snprintf(key, sizeof(key), "%s_%d", prefix, index);
        
        // Supla wymaga konkretnych typów, więc musimy je rozróżnić
        if (std::is_same<T, int32_t>::value || std::is_same<T, int>::value) {
            Supla::Storage::ConfigInstance()->setInt32(key, (int32_t)value);
        }
        // Tutaj możesz dodać obsługę innych typów (float, bool itp.)
        
        SUPLA_LOG_DEBUG("# Saved %s: %d", key, (int32_t)value);
    }

    // Uniwersalny ODCZYT
    template <typename T>
    static T load(const char* prefix, int index, T defaultValue) {
        char key[20];
        snprintf(key, sizeof(key), "%s_%d", prefix, index);
        
        T value = defaultValue;
        if (std::is_same<T, int32_t>::value || std::is_same<T, int>::value) {
            Supla::Storage::ConfigInstance()->getInt32(key, (int32_t*)&value);
        }
        
        SUPLA_LOG_DEBUG("# Loaded %s: %d", key, (int32_t)value);
        return value;
    }
};
