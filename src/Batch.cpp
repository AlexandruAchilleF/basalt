//
// Created by Flueraru Alexandru Achille on 21/12/2026.
//

#include "Batch.h"
#include <utility>
#include <numeric>

namespace {
    std::vector<std::size_t> allRows(std::size_t count) {
        std::vector<std::size_t> rows(count);
        std::iota(rows.begin(), rows.end(), 0);
        return rows;
    }
}

Batch::Batch(const RowGroup& rowGroup, std::vector<std::size_t> selectedRows)
    : rowGroup_(rowGroup), selectedRows_(std::move(selectedRows)) {}

Batch::Batch(const RowGroup& rowGroup)
    : Batch(rowGroup, allRows(rowGroup.rowCount())) {}

std::size_t Batch::size() const {
    return selectedRows_.size();
}

Batch Batch::keepWhere(std::size_t column, double lo, double hi) const {
    std::vector<std::size_t> newSelectedRows;
    for (std::size_t row : selectedRows_) {
        const double value = rowGroup_.get().valueAt(column, row);
        if (value >= lo && value <= hi) {
            newSelectedRows.push_back(row);
        }
    }
    return Batch(rowGroup_.get(), std::move(newSelectedRows));
}

double Batch::sum(std::size_t column) const {
    double total = 0.0;
    for (std::size_t row : selectedRows_) {
        total += rowGroup_.get().valueAt(column, row);
    }
    return total;
}

std::ostream& operator<<(std::ostream& os, const Batch& batch) {
    os << batch.rowGroup_.get() << "\n";
    os << "Selected rows: " << batch.size() << "/" << batch.rowGroup_.get().rowCount();
    return os;
}