/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchiang <kchiang@student.42kl.edu.my>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 18:28:21 by kchiang           #+#    #+#             */
/*   Updated: 2026/11/30 01:53:33 by kchiang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <cstddef>
#include <memory>
#include <algorithm>

template <template <typename, typename> class Container, typename T, typename A>
class PmergeMe
{
public:
    PmergeMe() {};
    PmergeMe(const Container<T, A>& data)
        : m_data(data), isLess(data)
    {
        m_size = m_data.size();
    };

    ~PmergeMe() {};
    PmergeMe(const PmergeMe& other)
    {
        if (this != &other)
            m_data = other.m_data;
    };
    PmergeMe& operator=(const PmergeMe& other)
    {
        if (this != &other)
            m_data = other.m_data;
        return (*this);
    };

    Container<T, A> sort()
    {
        IdxVector idx(m_data.size());
        for (std::size_t i = 0; i < m_data.size(); ++i)
            idx[i] = i;

        IdxVector sortedIdx = fordJohnsonSort(idx);

        Container<T, A> sortedData(m_data.size());
        for (std::size_t i = 0; i < sortedIdx.size(); ++i)
            sortedData[i] = m_data[sortedIdx[i]];
        m_data.swap(sortedData);
        return (m_data);
    };

private:
    typedef Container<std::size_t, std::allocator<std::size_t> > IdxVector;
    
    class IdxCompare
    {
    public:
        IdxCompare(const Container<T, A>& data) : m_container(data) {}
        ~IdxCompare() {}

        bool operator()(std::size_t a, std::size_t b) const
        {
            return (m_container[a] < m_container[b]);
        }
    
    private:
        const Container<T, A>& m_container;

        IdxCompare() {}
        IdxCompare operator=(const IdxCompare& other) {return (*this);};
    };

    Container<T, A> m_data;
    std::size_t m_size;
    IdxCompare isLess;

    IdxVector fordJohnsonSort(const IdxVector& idx)
    {
        std::size_t n = idx.size();
        if (n <= 1)
            return (idx);

        bool hasExtra = n % 2;
        int extraIdx = hasExtra ? idx[n - 1] : 0;
        IdxVector largerIdx, smallerIdx(m_size);
        for (std::size_t i = 0; i < n - 1; i += 2)
        {
            std::size_t a = idx[i];
            std::size_t b = idx[i + 1];
            if (m_data[a] < m_data[b])
                std::swap(a, b);
            largerIdx.push_back(a);
            smallerIdx[a] = b;
        }

        IdxVector sorted_a = fordJohnsonSort(largerIdx);
        return (JacobsthalInsertion(sorted_a, smallerIdx, hasExtra, extraIdx));
    };

    IdxVector JacobsthalInsertion(const IdxVector& sorted_a
        , const IdxVector& smallerIdx, const bool hasExtra, const int extraIdx)
    {
        std::size_t a_size = sorted_a.size();
        
        IdxVector main_chain, pending_chain;
        main_chain.push_back(smallerIdx[sorted_a[0]]);
        main_chain.insert(main_chain.end(), sorted_a.begin(), sorted_a.end());
        for (std::size_t i = 0; i < a_size; ++i)
            pending_chain.push_back(smallerIdx[sorted_a[i]]);
        if (hasExtra)
            pending_chain.push_back(extraIdx);
        
        std::size_t prev_j = 1;
        std::size_t current_j = 3;
        std::size_t pending_size = pending_chain.size();
        while (prev_j < pending_size)
        {
            for (std::size_t k = std::min(current_j, pending_size); k > prev_j; --k)
            {
                typename IdxVector::iterator end_it = main_chain.end();
                if (k <= a_size)
                    end_it = std::find(main_chain.begin(), main_chain.end()
                        , sorted_a[k - 1]);
                typename IdxVector::iterator insert_it = std::upper_bound(main_chain.begin()
                    , end_it, pending_chain[k - 1], isLess);
                main_chain.insert(insert_it, pending_chain[k - 1]);
            }
            std::size_t next_j = current_j + 2 * prev_j;
            prev_j = current_j;
            current_j = next_j;
        }
        return (main_chain);
    };
};

#endif