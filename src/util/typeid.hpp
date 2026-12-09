#ifndef SINGULARITY_TYPEID_HPP
#define SINGULARITY_TYPEID_HPP

namespace singularity {

/// @brief A unique identifier for a type, alias for 64-bit unsigned integer.
using TypeId = unsigned long long;

/// @brief Generates a new unique TypeId.
inline TypeId next_type_id() {
    static TypeId counter = 0;
    return counter++;
}

/// @brief Returns the unique TypeId for a given type T.
/// @tparam T The type for which to get the TypeId.
template <typename T>
TypeId get_type_id() {
    static const TypeId id = next_type_id();
    return id;
}

}

#endif // SINGULARITY_TYPEID_HPP