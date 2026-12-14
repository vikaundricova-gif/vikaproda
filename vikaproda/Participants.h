#pragma once
#include "Graph.h"

using Participant = long long (*)(const Graph&, int, int);

long long participant_1(const Graph& graph, int source, int sink);
long long participant_2(const Graph& graph, int source, int sink);
long long participant_3(const Graph& graph, int source, int sink);
long long participant_4(const Graph& graph, int source, int sink);
long long participant_5(const Graph& graph, int source, int sink);
