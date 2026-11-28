/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchiang <kchiang@student.42kl.edu.my>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 18:31:06 by kchiang           #+#    #+#             */
/*   Updated: 2026/11/28 23:20:22 by kchiang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"
#include <iostream>
#include <vector>
#include <deque>
#include <cstddef>
#include <sstream>
#include <sys/time.h>

namespace
{
    std::ostream& operator<<(std::ostream& out, const std::vector<int>& arr)
    {
        for (std::vector<int>::const_iterator it = arr.begin(); it != arr.end(); ++it)
        {
            out << *it;
            if (std::next(it) != arr.end())
                out << " ";
        }
        return (out);
    }

    std::ostream& operator<<(std::ostream& out, const std::deque<int>& arr)
    {
        for (std::deque<int>::const_iterator it = arr.begin(); it != arr.end(); ++it)
        {
            out << *it;
            if (std::next(it) != arr.end())
                out << " ";
        }
        return (out);
    }
}

int	main(int argc, char* argv[])
{
    if (argc < 2)
    {
        std::cerr << "Error\n";
        return (1);
    }
    std::vector<int> vec_array;
    std::deque<int> deq_array;
    for (int i = 1; i < argc; ++i)
    {
        std::stringstream ss(argv[i]);
        int num;
        if (!(ss >> num) || !ss.eof() || num < 0)
        {
            std::cerr << "Error\n";
            return (1);
        }
        vec_array.push_back(num);
        deq_array.push_back(num);
    }

    long long vec_diff, deq_diff;
    struct timeval start, end;
    std::cout << "Before:   " << vec_array << '\n';

    PmergeMe<std::vector<int>> vec_pmergeme(vec_array);
    gettimeofday(&start, NULL);
    vec_array = vec_pmergeme.sort();
    gettimeofday(&end, NULL);
    vec_diff = (end.tv_sec - start.tv_sec) * 1000000
        + (end.tv_usec - start.tv_usec);
        
    PmergeMe<std::deque<int>> deq_pmergeme(deq_array);
    gettimeofday(&start, NULL);
    deq_array = deq_pmergeme.sort();
    gettimeofday(&end, NULL);
    deq_diff = (end.tv_sec - start.tv_sec) * 1000000
        + (end.tv_usec - start.tv_usec);

    std::cout << "After:    " << vec_array << '\n';
    std::cout << "Time to process a range of 3000 elements with std::vecotr : "
        << vec_diff << " us\n";
    std::cout << "Time to process a range of 3000 elements with std::deque  : "
        << deq_diff << " us\n";
    return (0);
}