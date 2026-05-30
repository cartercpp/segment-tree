#pragma once

#include <stdexcept>
#include <initializer_list>
#include <vector>
#include <cstddef>

/*
	query(l, r) — aggregate over [l, r) in O(log n)
	update(i, v) — point update in O(log n)
	at(i) / operator[] — read single element (just query(i, i+1))
	size() — number of elements
	Construction from initializer_list, range, or (n, default_value)
*/

template <typename ValueType>
class segment_tree
{
public:

	// CONSTRUCTORS & STUFF

	segment_tree(std::initializer_list<ValueType> values)
		: m_sums(values.size() * 4, ValueType{}), m_size(values.size())
	{
		auto func = [&](this const auto& self, std::size_t node, std::size_t start,
						std::size_t end) -> void {
			if (end - start == 1)
			{
				m_sums[node] = *(values.begin() + start);
				return;
			}

			self(node * 2 + 1, start, start + (end - start) / 2);
			self(node * 2 + 2, start + (end - start) / 2, end);

			m_sums[node] = m_sums[node * 2 + 1] + m_sums[node * 2 + 2];
		};

		func(0, 0, values.size());
	}

	// METHODS & STUFF

	void update(std::size_t index, const ValueType& value)
	{
		if (index >= m_size)
			throw std::out_of_range{ "Out of bounds" };

		auto func = [&](this const auto& self, std::size_t node, std::size_t start,
						std::size_t end) -> void {
			if (end - start == 1)
			{
				m_sums[node] = value;
				return;
			}

			const std::size_t middle = (start + end) / 2;

			if (index < middle)
				self(node * 2 + 1, start, middle);
			else
				self(node * 2 + 2, middle, end);

			m_sums[node] = m_sums[node * 2 + 1] + m_sums[node * 2 + 2];
		};

		func(index, 0, m_size);
	}

	ValueType query(std::size_t low, std::size_t high) const
	{
		if (low >= high)
			throw std::invalid_argument{ "`low` should be < `high`" };
		else if (high > m_size)
			throw std::out_of_range{ "Out of bounds" };

		auto func = [&](this const auto& self, std::size_t node, std::size_t start,
						std::size_t end) -> ValueType {
			if ((end <= low) || (start >= high))
				return ValueType{};
			else if ((start >= low) && (high >= end))
				return m_sums[node];

			const std::size_t middle = (start + end) / 2;

			return self(node * 2 + 1, start, middle) + self(node * 2 + 2, middle, end);
		};

		return func(0, 0, m_size);
	}

	std::size_t size() const noexcept
	{
		return m_size;
	}

private:

	std::vector<ValueType> m_sums;
	std::size_t m_size;
};