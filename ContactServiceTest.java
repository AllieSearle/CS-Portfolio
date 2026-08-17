package contactservice;

import static org.junit.jupiter.api.Assertions.*;

import org.junit.jupiter.api.Test;

class ContactServiceTest {

	@Test
	void testAddContact() {
		ContactService service = new ContactService();
		Contact contact = new Contact("12345", "Allie", "Searle", "0123456789", "123 Main Street");
		
		assertDoesNotThrow(() -> service.addContact(contact));
	}
	
	@Test
	void testAddDuplicateContactId() {
		ContactService service = new ContactService();
		Contact contact1 = new Contact("12345", "Allie", "Searle", "0123456789", "123 Main Street");
		Contact contact2 = new Contact("12345", "Jane", "Smith", "1234567890", "456 Main Street");
		
		service.addContact(contact1);;
		
		assertThrows(IllegalArgumentException.class, () -> {
			service.addContact(contact2);
		});
	}
	@Test
	void testDeleteContact() {
		ContactService service = new ContactService();
		Contact contact = new Contact("12345", "Allie", "Searle", "0123456789", "123 Main Street"); 
		
		service.addContact(contact);
		
		assertDoesNotThrow(() -> service.deleteContact("12345"));
	}
	@Test
	void testDeleteContactNotFound() {
		ContactService service = new ContactService();
		
		assertThrows(IllegalArgumentException.class, () -> {
			service.deleteContact("12345");
		});
	}
	@Test
	void testUpdateContact() {
		ContactService service = new ContactService();
		Contact contact = new Contact("12345", "Allie", "Searle", "0123456789", "123 Main Street");
		
		service.addContact(contact);
		service.updateContact("12345", "Jane", "Smith", "1234567890", "456 Main Street");
		
		assertEquals("Jane", contact.getFirstName());
		assertEquals("Smith", contact.getLastName());
		assertEquals("1234567890", contact.getPhone());
		assertEquals("456 Main Street", contact.getAddress());
	}
	@Test
	void testUpdateContactNotFound() {
		ContactService service = new ContactService();
		
		assertThrows(IllegalArgumentException.class, () -> {
			service.updateContact("12345",  "Jane",  "Smith", "1234567890", "456 Main Street");
		});
		}
		}
	