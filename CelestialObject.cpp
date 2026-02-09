#include "CelestialObject.h"


// Constructor to initialize CelestialObject with essential properties
CelestialObject::CelestialObject(const vector<vector<bool>> &shape, ObjectType type, int start_row,
                                 int time_of_appearance)
        : shape(shape), object_type(type), starting_row(start_row), time_of_appearance(time_of_appearance) {
    right_rotation = nullptr;
    left_rotation = nullptr;
    next_celestial_object = nullptr;
}


// Copy constructor for CelestialObject
CelestialObject::CelestialObject(const CelestialObject *other)
        : shape(other->shape),  // Copy the 2D vector shape
          object_type(other->object_type),  // Copy the object type
          starting_row(other->starting_row),  // Copy the starting row
          time_of_appearance(other->time_of_appearance)  // Copy the time of appearance
{
    right_rotation = other->right_rotation;
    left_rotation = other->left_rotation;
    next_celestial_object = other->next_celestial_object;
}

// Function to delete rotations of a given celestial object. It should free the dynamically allocated
// memory for each rotation.
void CelestialObject::delete_rotations(CelestialObject *target) {
    if (!target) return;

    CelestialObject *current = target->right_rotation;
    while (current && current != target) {
        CelestialObject *to_delete = current;
        current = current->right_rotation;
        delete to_delete;
    }

    target->right_rotation = nullptr;
    target->left_rotation = nullptr;
}