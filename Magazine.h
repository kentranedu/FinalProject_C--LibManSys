/**
 * @file Magazine.h
 * @brief Magazine item in the library.
 */

#include "LibraryItem.h"

/**
 * @brief Magazine item in the library.
 */
class Magazine final : public LibraryItem {
    int issue;
public:
    /**
     * @brief Construct a new Magazine.
     * @param id Unique identifier
     * @param title Magazine title
     * @param issue Issue number
     */
    explicit Magazine(const std::string& id, const std::string& title, int issue);
    /** @brief Get the type of item. */
    std::string getType() const override;
    /** @brief Get the issue number. */
    int getIssue() const;
    std::unique_ptr<LibraryItem> clone() const override;
};
