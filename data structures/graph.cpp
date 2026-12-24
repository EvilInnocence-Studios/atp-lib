#include "graph.hpp"
#include "atc/atc.hpp"

#include <queue>

namespace ATC
{
	namespace DataStructures
	{
		Graph::Graph()
		{
		}

		Graph::~Graph()
		{
		}

		void Graph::addVertex(float value)
		{
			m_vertices.push_back(value);
		}

		void Graph::addEdge(unsigned int start, unsigned int end, float weight, bool biDirectional)
		{
			if(start >= m_vertices.size() || end >= m_vertices.size()) return;

			m_outEdges[start][end] = weight;
			if(biDirectional)
			{
				m_inEdges[end][start] = weight;
			}
		}

		Graph::VertexList Graph::next(unsigned int vertex)
		{
			Graph::VertexList vertices;
			if(m_outEdges.find(vertex) == m_outEdges.end()) return vertices;

			FOREACH(m_outEdges[vertex],edge)
			{
					vertices.insert((*edge).first);
			}

			return vertices;
		}

		Graph::VertexList Graph::prev(unsigned int vertex)
		{
			Graph::VertexList vertices;
			if(m_inEdges.find(vertex) == m_inEdges.end()) return vertices;

			FOREACH(m_inEdges[vertex],edge)
			{
					vertices.insert((*edge).first);
			}

			return vertices;
		}

		bool Graph::connected(unsigned int first, unsigned int second)
		{
			return m_outEdges.find(first) != m_outEdges.end() && m_outEdges[first].find(second) != m_outEdges[first].end();
		}

		float Graph::edgeWeight(unsigned int first, unsigned int second)
		{
			return connected(first,second)
				? m_outEdges[first][second]
				: 0.0f;
		}

		float Graph::vertexValue(unsigned int vertex)
		{
			return vertex < m_vertices.size()
				? m_vertices[vertex]
				: 0.0f;
		}

		void Graph::breadthFirst(unsigned int startVertex, Graph::Visitor* processor)
		{
			if(startVertex >= m_vertices.size()) return;

			std::set<unsigned int> visited;

			std::queue<unsigned int> vertices;
			vertices.push(startVertex);
			visited.insert(startVertex);
			while(!vertices.empty())
			{
				unsigned int curVertex = vertices.front();
				vertices.pop();

				if(!processor->process(this,curVertex)) return;

				Graph::VertexList nextVertices = next(curVertex);
				FOREACH(nextVertices,vertex)
				{
					if(visited.find(*vertex) != visited.end()) continue;

					vertices.push(*vertex);
					visited.insert(*vertex);
				}
			}
		}

		void Graph::depthFirst(unsigned int startVertex, Graph::Visitor* processor)
		{
			if(startVertex >= m_vertices.size()) return;

			std::vector<bool> visited;
			visited.resize(m_vertices.size(),false);

			_depthFirst(visited, startVertex, processor);
		}

		void Graph::_depthFirst(std::vector<bool>& visited, unsigned int curVertex, Graph::Visitor* processor)
		{
			if(!processor->process(this,curVertex)) return;

			visited[curVertex] = true;
			Graph::VertexList nextVertices = next(curVertex);
			FOREACH(nextVertices,vertex)
			{
				if(!visited[*vertex])
				{
					_depthFirst(visited,*vertex,processor);
				}
			}
		}
	}
}
