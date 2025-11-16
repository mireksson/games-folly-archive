////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Description	: Template Priority Queue by using STL
// Author		: Miroslaw Marcinkowski, mirek.box@home.se
// Created		: 2002-06-04
// Modified		: 2002-09-14
// Requirements : STL, prefered vector class
// Usage		: priorityQueue < vector<dataType> > className;
////////////////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef PRIORITY_QUEUE_H
#define PRIORITY_QUEUE_H

template <class TContainer> 
class priorityQueue
{
	private:
		bool m_bPointerReferanceCompare;
	protected:
		TContainer m_kContainer;

	public:
		typedef typename TContainer::value_type Tvalue_type;

		priorityQueue(bool bPointerReferanceCompare = false);
		virtual ~priorityQueue();

		void pointerReferanceCompare(bool bFlag)
		{ m_bPointerReferanceCompare = bFlag; }
		
		// Size handle
		unsigned int size();
		void reserve(unsigned int uiSize);
		bool empty();
		void clear();
		
		// Element handle
		void pushUp(unsigned int uiNodeIndex);
		void pushDown(unsigned int uiParentIndex);
		void pushUpdate(unsigned int uiIndex);
		void swap(unsigned int uiFirsIndex, unsigned int uiSecondIndex);
		void swap(typename Tvalue_type &firstElement, typename Tvalue_type &secondElement);

		// Search handle
		bool exists(typename Tvalue_type& element);
		int index(typename Tvalue_type& element);

		// Standard Heap protocol
		void push(const typename Tvalue_type &newElement);
		void pop();
		Tvalue_type &top();

		// Debug
		bool isHeap();
		
		// Operators
		typename Tvalue_type &operator[] (unsigned int iIndex);
};

////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Private
////////////////////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Protected
////////////////////////////////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Public
////////////////////////////////////////////////////////////////////////////////////////////////////////////


template <class TContainer>
priorityQueue<TContainer>::priorityQueue(bool bPointerReferanceCompare)
{
	m_bPointerReferanceCompare = bPointerReferanceCompare;
}

template <class TContainer>
priorityQueue<TContainer>::~priorityQueue()
{
	m_kContainer.clear();
}

template <class TContainer>
unsigned int priorityQueue <TContainer>::size()
{
	return m_kContainer.size();
}

template <class TContainer>
void priorityQueue <TContainer>::reserve(unsigned int uiSize)
{
	m_kContainer.reserve(uiSize);
}

template <class TContainer>
bool priorityQueue <TContainer>::empty()
{
	return m_kContainer.empty();
}

template <class TContainer>
void priorityQueue <TContainer>::clear()
{
	m_kContainer.clear();
}

//--------------------------------------------------------------------------------------------------------//

template <class TContainer>
void priorityQueue <TContainer>::pushUp(unsigned int uiNodeIndex)
{
	// assume tree is a heap, except at iNodeIndex
	// get parent
	unsigned int uiParentIndex = (uiNodeIndex-1)/2;
	// make while loop true if iNodeIndex is in range
	bool bMoreExtreme = true;
	while (uiNodeIndex > 0 && bMoreExtreme)
	{  
		// compare
		if (!m_bPointerReferanceCompare)
			bMoreExtreme = (m_kContainer[ uiNodeIndex ] > m_kContainer[ uiParentIndex ]);
		else
			bMoreExtreme = ((*m_kContainer[ uiNodeIndex ]) > (*m_kContainer[ uiParentIndex ]));
		// swap elements
		if (bMoreExtreme)
			swap(uiNodeIndex, uiParentIndex);
		// update indexes
		uiNodeIndex = uiParentIndex;
		uiParentIndex = (uiNodeIndex-1)/2;
	}
}

template <class TContainer>
void priorityQueue <TContainer>::pushDown(unsigned int uiParentIndex)
{
	// assume tree is a heap, except at iNodeIndex
	unsigned int uiHeapSize = m_kContainer.size();
	bool bMoreExtreme = false;
	if (uiParentIndex < uiHeapSize)
	{
		// get position of the left node
		unsigned int uiNodeIndex = 2*(uiParentIndex+1)-1;
		// if it "exists"
		if (uiNodeIndex < uiHeapSize)
		{
			// check if the right node is more "extreme" than the left
			if (uiNodeIndex+1 < uiHeapSize)
			{
				if (!m_bPointerReferanceCompare)
					bMoreExtreme = (m_kContainer[ uiNodeIndex+1 ] > m_kContainer[ uiNodeIndex ]);
				else
					bMoreExtreme = ((*m_kContainer[ uiNodeIndex+1 ]) > (*m_kContainer[ uiNodeIndex ]));
				if (bMoreExtreme)
					uiNodeIndex++;
			}
			// now we have most "extreme" node
			// compare with parent
			if (!m_bPointerReferanceCompare)
				bMoreExtreme = (m_kContainer[ uiNodeIndex ] > m_kContainer[ uiParentIndex ]);
			else
				bMoreExtreme = ((*m_kContainer[ uiNodeIndex ]) > (*m_kContainer[ uiParentIndex ]));
			// swap
			if (bMoreExtreme)
				swap(uiNodeIndex, uiParentIndex);
		}
		// make recursive calls if swap was made
		if (bMoreExtreme)
		{
			pushDown( 2*(uiParentIndex+1)-1 );
			pushDown( 2*(uiParentIndex+1) );
		}
	}
}


template <class TContainer>
void priorityQueue <TContainer>::pushUpdate(unsigned int uiIndex)
{
	pushUp(uiIndex);
	pushDown(uiIndex);

}

//--------------------------------------------------------------------------------------------------------//

template <class TContainer>
void priorityQueue <TContainer>::swap(unsigned int uiFirstIndex, unsigned int uiSecondIndex)
{
	Tvalue_type 
		swapElement = m_kContainer[uiFirstIndex];
	m_kContainer[uiFirstIndex] = m_kContainer[uiSecondIndex];
	m_kContainer[uiSecondIndex] = swapElement;
}


template <class TContainer>
void priorityQueue <TContainer>::swap(typename Tvalue_type &firstElement, typename Tvalue_type &secondElement)
{
	Tvalue_type 
		swapElement = firstElement;
	firstElement = secondElement;
	secondElement = swapElement;
}

//--------------------------------------------------------------------------------------------------------//

template <class TContainer>
bool priorityQueue <TContainer>::exists(typename Tvalue_type &element)
{
	bool bResult = false;
	unsigned int
		uiIndex = 0,
		uiSize = m_kContainer.size();
	while (uiIndex < iSize && (!bResult))
	{
		if (!m_bPointerReferanceCompare)
			bResult = (m_kContainer[ uiIndex++ ] == element);
		else
			bResult = ((*m_kContainer[ uiIndex++ ]) == *element);
	}
	return bResult;
}


template <class TContainer>
int priorityQueue <TContainer>::index(typename Tvalue_type &element)
{
	bool bResult = false;
	unsigned int 
		uiIndex = 0,
		uiSize = m_kContainer.size();
	while (uiIndex < uiSize && (!bResult))
	{
		if (!m_bPointerReferanceCompare)
			bResult = (m_kContainer[ uiIndex++ ] == element);
		else
			bResult = ((*m_kContainer[ uiIndex++ ]) == *element);
	}
	if (bResult)
		return --uiIndex;
	else
		return -1;
}

//--------------------------------------------------------------------------------------------------------//

template <class TContainer>
void priorityQueue <TContainer>::push(const typename Tvalue_type &newElement)
{
	m_kContainer.push_back(newElement);
	pushUp( m_kContainer.size()-1 );
}

template <class TContainer>
void priorityQueue <TContainer>::pop()
{
	// swap most extreme element with last element
	swap( 0, m_kContainer.size()-1 );
	// remove most extreme element from the last index
	m_kContainer.pop_back();
	// restore heap starting at 0 index
	// should be relative quick becouse the heap is now "heap like"
	pushDown( 0 );
}

template <class TContainer>
typename priorityQueue<TContainer>::Tvalue_type &priorityQueue <TContainer>::top()
{
	return m_kContainer[ 0 ];
}


template <class TContainer>
bool priorityQueue <TContainer>::isHeap()
{
	// assume array is a heap
	bool bResult = true;
	// initalize
	unsigned int uiHeapSize = m_kContainer.size(), 
		uiParentIndex = 0, 
		uiLastParentIndex = uiHeapSize / 2;
	if (uiLastParentIndex > 0 )
		uiLastParentIndex--;
	// while array is a heap, and there are parents to checkout
	while (bResult && (uiParentIndex <= uiLastParentIndex))
	{
		// get positions of the nodes
		unsigned int uiLeftNodeIndex  = 2*(uiParentIndex+1)-1,
					 uiRightNodeIndex = 2*(uiParentIndex+1);
		// parent must be more extreme (higher or less) than its nodes
		if (uiParentIndex < uiLastParentIndex)
		{
			if (!m_bPointerReferanceCompare)
				bResult = (m_kContainer[ uiParentIndex ] >= m_kContainer[ uiLeftNodeIndex ]) &&
				          (m_kContainer[ uiParentIndex ] >= m_kContainer[ uiRightNodeIndex ]);
			else
			{
				//bResult = ((*m_kContainer[ uiParentIndex ]) >= (*m_kContainer[ uiLeftNodeIndex ])) &&
						  //((*m_kContainer[ uiParentIndex ]) >= (*m_kContainer[ uiRightNodeIndex ]));
				bool b1 = ((*m_kContainer[ uiParentIndex ]) >= (*m_kContainer[ uiLeftNodeIndex ]));
				bool b2	= ((*m_kContainer[ uiParentIndex ]) >= (*m_kContainer[ uiRightNodeIndex ]));
				bResult = b1 && b2;
			}
		}
		// last parent to check, it may have 0, 1 or 2 nodes
		else
		{
			// check if left node exists, compare
			if (uiLeftNodeIndex < uiHeapSize)
			{
				if (!m_bPointerReferanceCompare)
					bResult = (m_kContainer[ uiParentIndex ] >= m_kContainer[ uiLeftNodeIndex ]);
				else
					bResult = ((*m_kContainer[ uiParentIndex ]) >= (*m_kContainer[ uiLeftNodeIndex ]));
			}
			// check if right node exists, compare
			if (bResult && (uiRightNodeIndex < uiHeapSize))
			{
				if (!m_bPointerReferanceCompare)
					bResult = (m_kContainer[ uiParentIndex ] >= m_kContainer[ uiRightNodeIndex ]);
				else
					bResult = ((*m_kContainer[ uiParentIndex ]) >= (*m_kContainer[ uiRightNodeIndex ]));
			}
		}
		// get next parent
		uiParentIndex++;
	}
	return bResult;
}

//--------------------------------------------------------------------------------------------------------//

template <class TContainer>
typename priorityQueue <TContainer>::Tvalue_type &priorityQueue <TContainer>::operator[] (unsigned int uiIndex)
{
	return m_kContainer[ uiIndex ];
}
 

#endif