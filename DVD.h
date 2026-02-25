/**
 * @file DVD.h
 * @brief DVD item in the library.
 */

#include "LibraryItem.h"

/**
 * @brief DVD item in the library.
 */
class DVD final : public LibraryItem {
    int duration;
public:
    /**
     * @brief Construct a new DVD.
     * @param id Unique identifier
     * @param title DVD title
     * @param duration Duration in minutes
     */
    explicit DVD(const std::string& id, const std::string& title, int duration);
    /** @brief Get the type of item. */
    std::string getType() const override;
    /** @brief Get the duration in minutes. */
    int getDuration() const;
    std::unique_ptr<LibraryItem> clone() const override;
};
