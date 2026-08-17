package contactservice;

import static org.junit.jupiter.api.Assertions.*;

import org.junit.jupiter.api.Test;

class ContactTest {

	@Test
	void testContactCreation() {
		Contact contact = new Contact("12345", "Allie", "Searle", "0123456789", "123 Main Street");
		
		assertEquals("12345", contact.getContactId());
		assertEquals("Allie", contact.getFirstName());
		assertEquals("Searle", contact.getLastName());
		assertEquals("0123456789", contact.getPhone());
		assertEquals("123 Main Street", contact.getAddress());
	}
	
	@Test
	void testContactIdTooLong() {
		assertThrows(IllegalArgumentException.class, () -> {
			new Contact("12345678901", "Allie", "Searle", "0123456789", "123 Main Street");
		});
	}
	
	@Test
	void testContactIdNull() {
		assertThrows(IllegalArgumentException.class, () -> {
			new Contact(null, "Allie", "Searle", "0123456789", "123 Main Street");
		});
		
	}
	@Test
	void testFirstNameNull() {
		assertThrows(IllegalArgumentException.class, () -> {
			new Contact("12345", null , "Searle", "0123456789", "123 Main Street");
		});
		
	}
	
	@Test
	void testFirstNameTooLong() {
		assertThrows(IllegalArgumentException.class, () -> {
			new Contact("12345", "AllieSearleS" , "Searle", "0123456789", "123 Main Street");
		});
		
	}
	@Test
	void testLastNameNull() {
		assertThrows(IllegalArgumentException.class, () -> {
			new Contact("12345", "Allie" , null , "0123456789", "123 Main Street");
		});
		
	}
	
	@Test
	void testLastNameTooLong() {
		assertThrows(IllegalArgumentException.class, () -> {
			new Contact("12345", "Allie" , "SearleSearle", "0123456789", "123 Main Street");
		});
		
	}
	@Test
	void testPhoneNotTenDigits() {
		assertThrows(IllegalArgumentException.class, () -> {
			new Contact("12345", "Allie", "Searle", "012345678", "123 Main Street");
		});
	}
	@Test
	void testPhoneContainsLetters() {
		assertThrows(IllegalArgumentException.class, () -> {
			new Contact("12345", "Allie", "Searle", "01234abcde", "123 Main Street");
		});
	}
		
	@Test
	void testPhoneNull() {
		assertThrows(IllegalArgumentException.class, () -> {
			new Contact("12345", "Allie", "Searle", null, "123 Main Street");
		});
	}
	@Test
	void testAddressTooLong() {
		assertThrows(IllegalArgumentException.class, () -> {
			new Contact("12345", "Allie" , "Searle", "0123456789", "12345678912456789123456789123456");
		});
		
	}
	@Test
	void testAddressNull() {
		assertThrows(IllegalArgumentException.class, () -> {
			new Contact("12345", "Allie" , "Searle", "0123456789", null);
		});
	}
	}
	
	