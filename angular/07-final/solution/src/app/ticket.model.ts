export interface Ticket {
  id: number;
  title: string;
  description: string;
  status: 'open' | 'in-progress' | 'resolved' | 'closed';
  priority: 'low' | 'medium' | 'high' | 'critical';
  assignee: string;
  createdAt: string;
  updatedAt: string;
}

export interface TicketComment {
  id: number;
  ticketId: number;
  author: string;
  content: string;
  createdAt: string;
}

export interface User {
  id: number;
  username: string;
  token: string;
}

export const TICKET_STATUS_OPTIONS = ['open', 'in-progress', 'resolved', 'closed'] as const;
export const TICKET_PRIORITY_OPTIONS = ['low', 'medium', 'high', 'critical'] as const;
