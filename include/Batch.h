//
// Created by Flueraru Alexandru Achille on 21/12/2026.
//

#ifndef OOP_BATCH_H
#define OOP_BATCH_H

#include <functional>
#include <vector>
#include <cstddef>
#include <ostream>
#include <utility>
#include "RowGroup.h"

class Batch {
    std::reference_wrapper<const RowGroup> rowGroup_;
    std::vector<std::size_t> selectedRows_;
    Batch(const RowGroup& rowGroup, std::vector<std::size_t> selectedRows);
public:
    explicit Batch(const RowGroup& rowGroup);
    Batch keepWhere(std::size_t column, double lo, double hi) const;
    double sum(std::size_t column) const;
    std::size_t size() const;
    friend std::ostream& operator<<(std::ostream& os, const Batch& batch);
};
#endif //OOP_BATCH_H