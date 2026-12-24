#ifndef ATC_ALGO_GRAPH_H
#define ATC_ALGO_GRAPH_H

#include <vector>
#include <map>
#include <set>

namespace ATC
{
	namespace DataStructures
	{
		class Graph
		{
			public:
				class Visitor
				{
					public:
						virtual bool process(Graph* graph, unsigned int curVertex) = 0;
				};

				typedef std::map<unsigned int, float> VertexEdges;
				typedef std::set<unsigned int> VertexList;

				Graph();
				~Graph();

				void addVertex(float value);
				void addEdge(unsigned int start, unsigned int end, float weight = 1.0f, bool biDirectional = true);

				VertexList next(unsigned int vertex);
				VertexList prev(unsigned int vertex);
				bool connected(unsigned int first, unsigned int second);
				float edgeWeight(unsigned int first, unsigned int second);
				float vertexValue(unsigned int vertex);

				void breadthFirst(unsigned int startVertex, Visitor* processor);
				void depthFirst(unsigned int startVertex, Visitor* processor);

			private:
				void _depthFirst(std::vector<bool>& visited, unsigned int curVertex, Visitor* processor);

				std::vector<float> m_vertices;
				std::map<unsigned int, VertexEdges> m_inEdges;
				std::map<unsigned int, VertexEdges> m_outEdges;
		};
	}
}

#endif
